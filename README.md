# GridPulse-Watchdog (Open-Source Telemetry Monitor)

Lightweight, zero-dependency **C++20 / NVML** telemetry daemon for Ubuntu Linux GPU nodes. Captures sub-second power transients, thermal drift, and stranded TDP headroom without modifying GPU power limits or requiring root privileges.

> **Looking for automated sub-millisecond peak-shaving & active cluster clamping?**  
> Contact **VectorGrid Core** (NVIDIA Inception, USPTO Patent Pending) for a free 3-day Shadow Mode cluster audit.

## Quick Build & Run (Ubuntu Linux)

```bash
g++ -O3 -std=c++20 gridpulse_watchdog.cpp -o gridpulse_watchdog -lnvidia-ml
./gridpulse_watchdog 250
```

*Outputs live CSV telemetry (`Timestamp, Power(W), TDP_Headroom(%), GPU_Util(%), Mem_Util(%), Temp(C)`) every 250ms until stopped with `Ctrl+C`.*
