#pragma once

#include <vector>

#include "..\gantt_chart.h"
#include "..\process.h"
#include "..\utils.h"

/**
 * Simulates the Highest Response Ratio Next (HRRN) scheduler.
 */
void HRRN(std::vector<Process>& processes, std::vector<GanttBlock>& timeline, std::vector<TimelineEvent>& events);
