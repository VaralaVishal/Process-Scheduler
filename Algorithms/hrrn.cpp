#include "hrrn.h"

/**
 * Executes Highest Response Ratio Next scheduling with timeline logging.
 * Response Ratio = (Waiting + Burst) / Burst; select the process with the max ratio.
 */
void HRRN(std::vector<Process>& processes, std::vector<GanttBlock>& timeline, std::vector<TimelineEvent>& events) {
    const int n = static_cast<int>(processes.size());
    int time = 0;
    int completed = 0;

    while (completed < n) {
        double bestRatio = -1.0;
        int bestIndex = -1;

        for (int i = 0; i < n; ++i) {
            auto& process = processes[i];
            if (process.finished || process.arrivalTime > time) {
                continue;
            }

            int waiting = time - process.arrivalTime;
            double ratio = static_cast<double>(waiting + process.burstTime) / process.burstTime;
            if (ratio > bestRatio) {
                bestRatio = ratio;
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
