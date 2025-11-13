#pragma once

#include <vector>

#include "..\gantt_chart.h"
#include "..\process.h"
#include "..\utils.h"

/**
 * Simulates the Round Robin scheduler with the provided quantum.
 */
void RoundRobin(std::vector<Process>& processes, int quantum, std::vector<GanttBlock>& timeline,
                std::vector<TimelineEvent>& events);
