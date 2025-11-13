#pragma once

#include <vector>

#include "..\gantt_chart.h"
#include "..\process.h"
#include "..\utils.h"

/**
 * Simulates the Shortest Remaining Finish Time (preemptive SJF) scheduler.
 */
void SRFT(std::vector<Process>& processes, std::vector<GanttBlock>& timeline, std::vector<TimelineEvent>& events);
