#include <iostream>

#include "gantt_chart.h"

/**
 * Prints a textual Gantt chart showing each execution block and its time window.
 */
void PrintGanttChart(const std::vector<GanttBlock>& timeline) {
    if (timeline.empty()) {
        std::cout << "\nGantt Chart: (no execution recorded)\n";
        return;
    }

    std::cout << "\nGantt Chart:\n";
    for (const auto& block : timeline) {
        std::cout << "| " << block.label << " (" << block.start << "-" << block.end << ") ";
    }
    std::cout << "|\n";
}
