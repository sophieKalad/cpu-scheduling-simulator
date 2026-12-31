#ifndef INPUT_H
#define INPUT_H

#include <string>
#include <vector>
#include "common.h"

// All data read from standard input for one simulation.
struct InputData{
    std::string mode;
    std::vector<Policy> policies;
    int lastInstant; 
    std::vector<Process> processes;
};

// Read the complete simulation description from standard input.
InputData readInput();

#endif