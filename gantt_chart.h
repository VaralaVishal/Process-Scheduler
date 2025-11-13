#pragma once

#include <string>
#include <vector>

/**
 * Represents a contiguous CPU execution slice for inclusion in the textual Gantt chart.
 */
struct GanttBlock {
    std::string label;
    int start = 0;
    int end = 0;
};

/**
 * Renders the Gantt chart timeline, showing the process and its start-end window.
 */
void PrintGanttChart(const std::vector<GanttBlock>& timeline);
