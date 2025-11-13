#include <limits>

#include "SRFT.h"

/**
 * Executes the preemptive SRFT algorithm, logging timeline events per dispatch.
 */
void SRFT(std::vector<Process>& processes, std::vector<GanttBlock>& timeline, std::vector<TimelineEvent>& events) {
    const int n = static_cast<int>(processes.size());
    if (n == 0) {
        return;
    }

    for (auto& process : processes) {
        process.remainingTime = process.burstTime;
        process.finished = false;
    }

    int time = 0;
    int completed = 0;
    int currentIndex = -1;
    int blockStart = 0;

    while (completed < n) {
        int minRemaining = std::numeric_limits<int>::max();
        int nextIndex = -1;

        for (int i = 0; i < n; ++i) {
            auto& process = processes[i];
            if (process.arrivalTime <= time && process.remainingTime > 0 && process.remainingTime < minRemaining) {
                minRemaining = process.remainingTime;
                nextIndex = i;
            }
        }

        if (nextIndex == -1) {
            if (currentIndex != -1 && blockStart != time) {
                GanttBlock block{GetProcessLabel(processes[currentIndex]), blockStart, time};
                timeline.push_back(block);
                currentIndex = -1;
            }
            ++time;
            continue;
        }

        if (nextIndex != currentIndex) {
            if (currentIndex != -1) {
                GanttBlock block{GetProcessLabel(processes[currentIndex]), blockStart, time};
                timeline.push_back(block);
            }
            blockStart = time;
            bool resumed = processes[nextIndex].firstStartTime != -1 && processes[nextIndex].remainingTime < processes[nextIndex].burstTime;
            RecordStartEvent(processes[nextIndex], time, events, resumed);
            currentIndex = nextIndex;
        }

        processes[currentIndex].remainingTime--;
        ++time;

        if (processes[currentIndex].remainingTime == 0) {
            RecordFinishEvent(processes[currentIndex], time, events);
            processes[currentIndex].finished = true;
            ++completed;
            GanttBlock block{GetProcessLabel(processes[currentIndex]), blockStart, time};
            timeline.push_back(block);
            currentIndex = -1;
        }
    }
}
