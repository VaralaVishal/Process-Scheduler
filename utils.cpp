#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

#include "utils.h"

/**
 * Returns a human-friendly identifier, preferring the provided name if available.
 */
std::string GetProcessLabel(const Process& process) {
    if (!process.name.empty()) {
        return process.name;
    }
    return "P" + std::to_string(process.pid);
}

namespace {

/** Ensures the logs directory exists before writing the CSV file. */
void EnsureLogsDirectory(const std::string& path) {
#ifdef _WIN32
    _mkdir(path.c_str());
#else
    mkdir(path.c_str(), 0755);
#endif
}

}  // namespace

/**
 * Computes process-level metrics (waiting = CT - AT - BT, turnaround = CT - AT, response)
 * and aggregates CPU utilization = busy/simulation * 100 plus throughput = count/simulation.
 */
ScheduleMetrics CalculateMetrics(std::vector<Process>& processes) {
    ScheduleMetrics metrics;
    if (processes.empty()) {
        return metrics;
    }

    long long sumWaiting = 0;
    long long sumTurnaround = 0;
    long long sumResponse = 0;
    int minArrival = processes.front().arrivalTime;
    int maxCompletion = processes.front().completionTime;
    int totalBurst = 0;

    for (auto& p : processes) {
        p.turnaroundTime = p.completionTime - p.arrivalTime;
        p.waitingTime = p.turnaroundTime - p.burstTime;
        if (p.waitingTime < 0) {
            p.waitingTime = 0;
        }

        if (p.responseTime < 0 && p.firstStartTime >= 0) {
            p.responseTime = p.firstStartTime - p.arrivalTime;
        } else if (p.responseTime < 0) {
            p.responseTime = p.waitingTime;
        }

        sumWaiting += p.waitingTime;
        sumTurnaround += p.turnaroundTime;
        sumResponse += p.responseTime;
        totalBurst += p.burstTime;
        minArrival = std::min(minArrival, p.arrivalTime);
        maxCompletion = std::max(maxCompletion, p.completionTime);
    }

    const double count = static_cast<double>(processes.size());
    metrics.avgWaiting = sumWaiting / count;
    metrics.avgTurnaround = sumTurnaround / count;
    metrics.avgResponse = sumResponse / count;
    metrics.cpuBusyTime = totalBurst;
    metrics.totalSimulationTime = std::max(1, maxCompletion - minArrival);
    metrics.cpuUtilization =
        metrics.totalSimulationTime > 0 ? (static_cast<double>(totalBurst) / metrics.totalSimulationTime) * 100.0 : 0.0;
    metrics.throughput =
        metrics.totalSimulationTime > 0 ? static_cast<double>(processes.size()) / metrics.totalSimulationTime : 0.0;
    return metrics;
}

/**
 * Prints the per-process metrics table with aligned columns for clarity.
 */
void PrintProcessTable(const std::vector<Process>& processes) {
    std::cout << "\nPer-Process Metrics:\n";
    std::cout << std::left << std::setw(8) << "PID" << std::setw(10) << "Arrival" << std::setw(8) << "Burst"
              << std::setw(12) << "Complete" << std::setw(12) << "Turnaround" << std::setw(10) << "Waiting"
              << std::setw(10) << "Response"
              << "\n";
    for (const auto& p : processes) {
        std::cout << std::left << std::setw(8) << GetProcessLabel(p) << std::setw(10) << p.arrivalTime << std::setw(8)
                  << p.burstTime << std::setw(12) << p.completionTime << std::setw(12) << p.turnaroundTime
                  << std::setw(10) << p.waitingTime << std::setw(10) << p.responseTime << "\n";
    }
}

/**
 * Prints the aggregated CPU utilization and throughput summary banner.
 */
void PrintSummaryMetrics(const ScheduleMetrics& metrics) {
    std::cout << "\n===== CPU Scheduling Summary =====\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Avg Waiting Time: " << metrics.avgWaiting << " ms\n";
    std::cout << "Avg Turnaround Time: " << metrics.avgTurnaround << " ms\n";
    std::cout << "Avg Response Time: " << metrics.avgResponse << " ms\n";
    std::cout << "CPU Utilization: " << metrics.cpuUtilization << " %\n";
    std::cout << "Throughput: " << metrics.throughput << " processes/unit time\n";
    std::cout << "==================================\n";
    std::cout.unsetf(std::ios::fixed);
    std::cout << std::setprecision(6);
}

/**
 * Saves the execution log for downstream Python-based visualization.
 */
void ExportScheduleCSV(const std::vector<TimelineEvent>& events, const std::string& filePath) {
    EnsureLogsDirectory("logs");
    std::ofstream out(filePath);
    if (!out.is_open()) {
        std::cerr << "Failed to write schedule log at " << filePath << "\n";
        return;
    }

    out << "time,process,event\n";
    for (const auto& e : events) {
        out << e.time << ',' << e.process << ',' << e.event << '\n';
    }
}

/**
 * Captures when a process first acquires the CPU and optionally when it resumes.
 */
void RecordStartEvent(Process& process, int currentTime, std::vector<TimelineEvent>& events, bool resumed) {
    if (process.firstStartTime == -1) {
        process.firstStartTime = currentTime;
        process.responseTime = currentTime - process.arrivalTime;
    }

    TimelineEvent event;
    event.time = currentTime;
    event.process = GetProcessLabel(process);
    event.event = resumed ? "resume" : "start";
    events.push_back(event);
}

/**
 * Captures the completion of a process for both reporting and CSV export.
 */
void RecordFinishEvent(Process& process, int finishTime, std::vector<TimelineEvent>& events) {
    process.completionTime = finishTime;

    TimelineEvent event;
    event.time = finishTime;
    event.process = GetProcessLabel(process);
    event.event = "finish";
    events.push_back(event);
}
