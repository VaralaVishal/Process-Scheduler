#include <algorithm>
#include <queue>

#include "round_robin.h"

/**
 * Runs the Round Robin scheduler with quantum slices and emits execution events.
 */
void RoundRobin(std::vector<Process>& processes, int quantum, std::vector<GanttBlock>& timeline,
                std::vector<TimelineEvent>& events) {
    const int n = static_cast<int>(processes.size());
    if (n == 0 || quantum <= 0) {
        return;
    }

    for (auto& process : processes) {
        process.remainingTime = process.burstTime;
        process.finished = false;
    }

    std::queue<int> ready;
    std::vector<bool> enqueued(n, false);
    int time = 0;
    int completed = 0;

    auto enqueueArrivals = [&](int currentTime) {
        for (int i = 0; i < n; ++i) {
            if (!enqueued[i] && processes[i].arrivalTime <= currentTime) {
                ready.push(i);
                enqueued[i] = true;
            }
        }
    };

    while (completed < n) {
        enqueueArrivals(time);

        if (ready.empty()) {
            ++time;
            continue;
        }

        int index = ready.front();
        ready.pop();
        auto& process = processes[index];
        bool resumed = process.firstStartTime != -1 && process.remainingTime < process.burstTime;
        RecordStartEvent(process, time, events, resumed);

        GanttBlock block;
        block.label = GetProcessLabel(process);
        block.start = time;

        int runTime = std::min(quantum, process.remainingTime);
        process.remainingTime -= runTime;
        time += runTime;
        block.end = time;
        timeline.push_back(block);

        enqueueArrivals(time);

        if (process.remainingTime > 0) {
            ready.push(index);
        } else {
            RecordFinishEvent(process, time, events);
            process.finished = true;
            ++completed;
        }
    }
}
