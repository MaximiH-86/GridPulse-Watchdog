#include <iostream>
#include <chrono>
#include <thread>
#include <csignal>
#include <atomic>
#include <iomanip>
#include <nvml.h>

std::atomic<bool> running(true);
void handle_sigint(int) { running = false; }

int main(int argc, char* argv[]) {
    std::signal(SIGINT, handle_sigint);
    unsigned int interval_ms = (argc > 1) ? std::stoi(argv[1]) : 250;

    if (nvmlInit() != NVML_SUCCESS) {
        std::cerr << "NVML Init failed. Ensure NVIDIA drivers are installed.\n";
        return 1;
    }

    unsigned int device_count = 0;
    nvmlDeviceGetCount(&device_count);
    if (device_count == 0) {
        std::cerr << "No NVIDIA GPUs detected.\n";
        nvmlShutdown();
        return 1;
    }

    nvmlDevice_t device;
    nvmlDeviceGetHandleByIndex(0, &device);

    char name[NVML_DEVICE_NAME_BUFFER_SIZE];
    unsigned int default_limit_mw = 0;
    nvmlDeviceGetName(device, name, NVML_DEVICE_NAME_BUFFER_SIZE);
    nvmlDeviceGetPowerManagementDefaultLimit(device, &default_limit_mw);

    std::cout << "[GridPulse-Watchdog] Read-Only Telemetry Active | GPU: " << name
              << " | TDP Ceiling: " << (default_limit_mw / 1000.0) << "W\n";
    std::cout << "Timestamp(ms),Power(W),TDP_Headroom(%),GPU_Util(%),Mem_Util(%),Temp(C)\n";

    auto start_time = std::chrono::steady_clock::now();

    while (running) {
        unsigned int power_mw = 0, temp = 0;
        nvmlUtilization_t util{0, 0};

        nvmlDeviceGetPowerUsage(device, &power_mw);
        nvmlDeviceGetTemperature(device, NVML_TEMPERATURE_GPU, &temp);
        nvmlDeviceGetUtilizationRates(device, &util);

        double power_w = power_mw / 1000.0;
        double default_w = default_limit_mw / 1000.0;
        double headroom_pct = ((default_w - power_w) / default_w) * 100.0;
        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start_time).count();

        std::cout << elapsed_ms << ","
                  << std::fixed << std::setprecision(1) << power_w << ","
                  << std::setprecision(1) << headroom_pct << ","
                  << util.gpu << ","
                  << util.memory << ","
                  << temp << "\n";

        std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms));
    }

    nvmlShutdown();
    std::cout << "\n[GridPulse-Watchdog] Clean shutdown.\n";
    return 0;
}
