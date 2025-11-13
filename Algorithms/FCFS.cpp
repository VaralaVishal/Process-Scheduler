#include <algorithm>

#include "FCFS.h"

/**
 * Executes FCFS scheduling while recording Gantt blocks and timeline events.
 */
void FCFS(std::vector<Process>& processes, std::vector<GanttBlock>& timeline, std::vector<TimelineEvent>& events) {
    std::sort(processes.begin(), processes.end(),
              [](const Process& a, const Process& b) { return a.arrivalTime < b.arrivalTime; });

    int time = 0;
    for (auto& process : processes) {
        if (time < process.arrivalTime) {
            time = process.arrivalTime;
        }

        RecordStartEvent(process, time, events);
        GanttBlock block;
        block.label = GetProcessLabel(process);
        block.start = time;
        time += process.burstTime;
        block.end = time;
        RecordFinishEvent(process, time, events);
        process.finished = true;
        timeline.push_back(block);
    }
}
