#pragma once

#include <string>
#include <vector>

#include "process.h"

/**
 * Captures lifecycle events (start/resume/finish) for export to analytics tooling.
 */
struct TimelineEvent {
    int time = 0;
    std::string process;
    std::string event;
};

/**
 * Aggregated performance metrics derived from the finished schedule.
 */
struct ScheduleMetrics {
    double avgWaiting = 0.0;
    double avgTurnaround = 0.0;
    double avgResponse = 0.0;
    double cpuUtilization = 0.0;
    double throughput = 0.0;
    int totalSimulationTime = 0;
    int cpuBusyTime = 0;
};

/**
 * Returns a human-readable identifier for a process, falling back to Px when unnamed.
 */
std::string GetProcessLabel(const Process& process);

/**
 * Computes per-process metrics (waiting/turnaround/response) and returns the aggregated view.
 */
ScheduleMetrics CalculateMetrics(std::vector<Process>& processes);

/**
 * Prints a per-process table summarizing arrival/burst and computed metrics.
 */
void PrintProcessTable(const std::vector<Process>& processes);

/**
 * Prints the aggregated CPU scheduling summary to the console.
 */
void PrintSummaryMetrics(const ScheduleMetrics& metrics);

/**
 * Persists the captured timeline events in CSV format for the Python Gantt tooling.
 */
void ExportScheduleCSV(const std::vector<TimelineEvent>& events, const std::string& filePath);

/**
 * Records the first start or subsequent resume of a process and updates response metadata.
 */
void RecordStartEvent(Process& process, int currentTime, std::vector<TimelineEvent>& events, bool resumed = false);

/**
 * Records the completion of a process for both reporting and CSV export.
 */
void RecordFinishEvent(Process& process, int finishTime, std::vector<TimelineEvent>& events);
