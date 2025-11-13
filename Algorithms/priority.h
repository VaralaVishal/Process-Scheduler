#pragma once

#include <vector>

#include "..\gantt_chart.h"
#include "..\process.h"
#include "..\utils.h"

/**
 * Simulates the non-preemptive priority scheduler with optional aging.
 */
void PriorityScheduling(std::vector<Process>& processes, std::vector<GanttBlock>& timeline,
                        std::vector<TimelineEvent>& events, int agingInterval);
