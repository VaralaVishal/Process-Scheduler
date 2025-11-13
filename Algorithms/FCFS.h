#pragma once

#include <vector>

#include "..\gantt_chart.h"
#include "..\process.h"
#include "..\utils.h"

/**
 * Simulates the FCFS (First Come First Served) scheduling discipline.
 */
void FCFS(std::vector<Process>& processes, std::vector<GanttBlock>& timeline, std::vector<TimelineEvent>& events);
