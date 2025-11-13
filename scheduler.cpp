#include "scheduler.h"

#include <iostream>
#include <string>

#include "gantt_chart.h"
#include "utils.h"

namespace {

/** Resets bookkeeping fields so that each run starts from a clean slate. */
void ResetProcessState(std::vector<Process>& processes) {
    for (auto& process : processes) {
        if (process.name.empty()) {
            process.name = "P" + std::to_string(process.pid);
        }
        process.remainingTime = process.burstTime;
        process.completionTime = 0;
        process.turnaroundTime = 0;
        process.waitingTime = 0;
        process.responseTime = -1;
        process.firstStartTime = -1;
        process.finished = false;
    }
}

}  // namespace

/**
 * Runs the selected scheduler, prints reports, and exports the execution log.
 */
void RunScheduler(SchedulingAlgo algo, std::vector<Process>& processes, int timeQuantum) {
    ResetProcessState(processes);

    std::vector<GanttBlock> timeline;
    std::vector<TimelineEvent> events;

    constexpr int kDefaultAgingInterval = 5;

    switch (algo) {
        case SchedulingAlgo::FCFS:
            FCFS(processes, timeline, events);
            break;
        case SchedulingAlgo::SJF:
            SJF(processes, timeline, events);
            break;
        case SchedulingAlgo::SRFT:
            SRFT(processes, timeline, events);
            break;
        case SchedulingAlgo::PRIORITY:
            PriorityScheduling(processes, timeline, events, kDefaultAgingInterval);
            break;
        case SchedulingAlgo::ROUND_ROBIN:
            RoundRobin(processes, timeQuantum, timeline, events);
            break;
        case SchedulingAlgo::HRRN:
            HRRN(processes, timeline, events);
            break;
        default:
            std::cerr << "Unknown scheduling algorithm.\n";
            return;
    }

    const auto metrics = CalculateMetrics(processes);
    PrintGanttChart(timeline);
    PrintProcessTable(processes);
    PrintSummaryMetrics(metrics);
    ExportScheduleCSV(events, "logs/schedule_log.csv");
}
