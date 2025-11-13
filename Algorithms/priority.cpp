#include <algorithm>
#include <limits>

#include "priority.h"

/**
 * Executes priority scheduling with simple aging to prevent starvation.
 */
void PriorityScheduling(std::vector<Process>& processes, std::vector<GanttBlock>& timeline,
                        std::vector<TimelineEvent>& events, int agingInterval) {
    const int n = static_cast<int>(processes.size());
    int time = 0;
    int completed = 0;

    while (completed < n) {
        int bestIndex = -1;
        int bestPriority = std::numeric_limits<int>::max();

        for (int i = 0; i < n; ++i) {
            auto& process = processes[i];
            if (process.finished || process.arrivalTime > time) {
                continue;
            }

            int effectivePriority = process.priority;
            if (agingInterval > 0) {
                // Lower numeric values represent higher priority, so aging decreases the value.
                int waited = time - process.arrivalTime;
                int boosts = waited > 0 ? waited / agingInterval : 0;
                effectivePriority = std::max(0, process.priority - boosts);
            }

            if (effectivePriority < bestPriority ||
                (effectivePriority == bestPriority && bestIndex != -1 &&
                 process.arrivalTime < processes[bestIndex].arrivalTime)) {
                bestPriority = effectivePriority;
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
