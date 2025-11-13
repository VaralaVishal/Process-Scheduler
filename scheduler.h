#pragma once
#include <vector>
#include "process.h"
#include "Algorithms/FCFS.h"
#include "Algorithms/SRFT.h"
#include "Algorithms/hrrn.h"
#include "Algorithms/priority.h"
#include "Algorithms/round_robin.h"
#include "Algorithms/sjf.h"

enum class SchedulingAlgo {
    FCFS,
    SJF,
    SRFT,
    PRIORITY,
    ROUND_ROBIN,
    HRRN
};

/**
 * Dispatches the selected scheduling algorithm and prints the resulting reports.
 */
void RunScheduler(SchedulingAlgo algo, std::vector<Process>& processes, int timeQuantum = 2);
