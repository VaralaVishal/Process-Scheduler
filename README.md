# Process‑Scheduler
A C++ simulation of CPU process scheduling with Gantt chart visualization and Python plotting.

## Overview
This project simulates CPU scheduling using modular C++ code and provides a Python-based Gantt chart visualization.

## Features
- CPU scheduling algorithms
- Gantt chart creation
- Python matplotlib visualization
- Modular architecture
- Logs & input handling

## Project Structure
- process.h/.cpp – Process class
- scheduler.h/.cpp – Scheduling algorithms
- gantt_chart.h/.cpp – Gantt chart generator
- utils.h/.cpp – Helper utilities
- main.cpp – Driver file
- plot_schedule.py – Gantt chart plotter
- logs/ – Generated outputs
- input.txt – Sample process list

## Build & Run
### Compile
```
g++ -std=c++11 main.cpp scheduler.cpp process.cpp utils.cpp gantt_chart.cpp -o scheduler
```

### Execute
```
./scheduler
```

### Visualize
```
python3 plot_schedule.py
```

## Input Format
Each line:
```
<ProcessID> <ArrivalTime> <BurstTime> [Priority]
```

## Example
```
P1 0 5
P2 1 3
P3 2 8
```

## Author
**Varala Vishal (2025)**
