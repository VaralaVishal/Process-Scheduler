#pragma once

#include <vector>

#include "..\gantt_chart.h"
#include "..\process.h"
#include "..\utils.h"

/**
 * Simulates the non-preemptive Shortest Job First scheduler.
 */
void SJF(std::vector<Process>& processes, std::vector<GanttBlock>& timeline, std::vector<TimelineEvent>& events);
