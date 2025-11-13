#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "process.h"
#include "scheduler.h"

namespace {

/** Reads an integer from stdin that is constrained to be >= minValue. */
int PromptInt(const std::string& message, int minValue) {
    int value = 0;
    while (true) {
        std::cout << message;
        if (std::cin >> value && value >= minValue) {
            return value;
        }
        std::cout << "Please enter a value >= " << minValue << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

/** Populates the process list interactively through the console. */
void ManualProcessEntry(std::vector<Process>& processes) {
    processes.clear();
    int count = PromptInt("Enter number of processes: ", 1);

    for (int i = 0; i < count; ++i) {
        Process process;
        process.pid = i + 1;
        process.name = "P" + std::to_string(process.pid);
        std::cout << "\nEnter details for " << process.name << ":\n";
        process.arrivalTime = PromptInt("Arrival Time: ", 0);
        process.burstTime = PromptInt("Burst Time: ", 1);
        process.priority = PromptInt("Priority (lower value is higher priority): ", 0);
        processes.push_back(process);
    }
}

/** Attempts to load process definitions from input.txt. */
bool LoadProcessesFromFile(const std::string& path, std::vector<Process>& processes) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    processes.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::istringstream iss(line);
        std::string pidToken;
        if (!(iss >> pidToken)) {
            continue;
        }
        if (pidToken == "PID" || pidToken == "pid") {
            continue;
        }

        int arrival = 0;
        int burst = 0;
        int priority = 0;
        if (!(iss >> arrival >> burst >> priority)) {
            continue;
        }

        Process process;
        process.pid = static_cast<int>(processes.size()) + 1;
        process.name = pidToken;
        process.arrivalTime = arrival;
        process.burstTime = burst;
        process.priority = priority;
        processes.push_back(process);
    }

    return !processes.empty();
}

/** Presents the scheduler menu and returns the selected enum. */
SchedulingAlgo PromptAlgorithmSelection() {
    int choice = 0;
    while (true) {
        std::cout << "\nSelect Scheduling Algorithm:\n"
                  << "1) FCFS\n"
                  << "2) SJF (Non-Preemptive)\n"
                  << "3) SRFT (Preemptive SJF)\n"
                  << "4) Priority (with aging)\n"
                  << "5) Round Robin\n"
                  << "6) HRRN\n"
                  << "Enter your choice: ";
        if (std::cin >> choice && choice >= 1 && choice <= 6) {
            break;
        }
        std::cout << "Invalid choice. Please try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    switch (choice) {
        case 1: return SchedulingAlgo::FCFS;
        case 2: return SchedulingAlgo::SJF;
        case 3: return SchedulingAlgo::SRFT;
        case 4: return SchedulingAlgo::PRIORITY;
        case 5: return SchedulingAlgo::ROUND_ROBIN;
        case 6: return SchedulingAlgo::HRRN;
        default: return SchedulingAlgo::FCFS;
    }
}

}  // namespace

/** Entry point that orchestrates input collection and scheduler execution. */
int main() {
    std::vector<Process> processes;
    const std::string inputPath = "input.txt";

    bool loadedFromFile = LoadProcessesFromFile(inputPath, processes);
    if (loadedFromFile) {
        char useLoaded = 'y';
        std::cout << "Detected " << processes.size() << " processes in " << inputPath
                  << ". Use this data? (y/n): ";
        std::cin >> useLoaded;
        if (useLoaded == 'n' || useLoaded == 'N') {
            ManualProcessEntry(processes);
        } else {
            std::cout << "Using processes from " << inputPath << ".\n";
        }
    } else {
        std::cout << "Input file not found or empty. Switching to manual entry.\n";
        ManualProcessEntry(processes);
    }

    if (processes.empty()) {
        std::cerr << "No processes were provided. Exiting.\n";
        return 1;
    }

    SchedulingAlgo algo = PromptAlgorithmSelection();
    int quantum = 2;
    if (algo == SchedulingAlgo::ROUND_ROBIN) {
        quantum = PromptInt("Enter Time Quantum: ", 1);
    }

    RunScheduler(algo, processes, quantum);
    return 0;
}
