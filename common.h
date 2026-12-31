#ifndef COMMON_H
#define COMMON_H
#include <vector>

// Process data
struct Process {
    char name;             // Process identifier
    int arrivalTime;       // Time when the process enters the system
    int serviceTime;       // Required CPU time (or input priority for Aging)
    int initialPriority;   // Original priority used by Aging
};

// Scheduling policy
struct Policy {
    int id;       // Scheduling algorithm number (1 through 8)
    int quantum;  // Quantum for RR and Aging
};

// Process states
// State of a process during one time unit
enum class State { Blank, Ready, Running };

// Simulation results: one row per process, one column per time slot.
// A finish time of -1 means the process has not finished.
struct SimulationResult {
    std::vector<std::vector<State>> timeline;
    std::vector<int> finishTime;
};
#endif
