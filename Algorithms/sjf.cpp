#include <limits>

#include "sjf.h"

/**
 * Executes the non-preemptive SJF algorithm while emitting reporting artifacts.
 */
void SJF(std::vector<Process>& processes, std::vector<GanttBlock>& timeline, std::vector<TimelineEvent>& events) {
    const int n = static_cast<int>(processes.size());
    int time = 0;
    int completed = 0;

    while (completed < n) {
        int bestIndex = -1;
        int bestBurst = std::numeric_limits<int>::max();

        for (int i = 0; i < n; ++i) {
            auto& process = processes[i];
            if (process.finished || process.arrivalTime > time) {
                continue;
            }

            if (process.burstTime < bestBurst) {
                bestBurst = process.burstTime;
                bestIndex = i;
            }
        }

        if (bestIndex == -1) {
            ++time;
            continue;
        }

        auto& process = processes[bestIndex];
        RecordStartEvent(process, time, events);

        GanttBlock block;
        block.label = GetProcessLabel(process);
        block.start = time;
        time += process.burstTime;
        block.end = time;

        RecordFinishEvent(process, time, events);
        process.finished = true;
        ++completed;
        timeline.push_back(block);
    }
}
