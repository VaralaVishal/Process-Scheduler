#pragma once

#include <string>

// Describes broad categories a process can belong to for future extensions.
enum class ProcessType {
    SYSTEM,
    REALTIME,
    INTERACTIVE,
    BACKGROUND
};

/**
 * Represents an individual process with all of the bookkeeping fields required by the
 * schedulers and the reporting layer.
 */
struct Process {
    int pid = 0;
    std::string name;
    int arrivalTime = 0;
    int burstTime = 0;
    int remainingTime = 0;
    int priority = 0;
    int completionTime = 0;
    int turnaroundTime = 0;
    int waitingTime = 0;
    int responseTime = -1;
    int firstStartTime = -1;
    bool finished = false;

    ProcessType type = ProcessType::BACKGROUND;
    int deadline = -1;
};
