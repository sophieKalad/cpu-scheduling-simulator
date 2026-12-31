#ifndef PERSONA_H
#define PERSONA_H

#include <vector>
#include "common.h"

// Each function takes the process list and simulation end time, then returns
// the generated timeline and finish times. RR also takes its quantum.
SimulationResult runFCFS(const std::vector<Process>& processes, int lastInstant);
SimulationResult runRR(const std::vector<Process>& processes, int lastInstant, int quantum);
SimulationResult runSPN(const std::vector<Process>& processes, int lastInstant);
SimulationResult runSRT(const std::vector<Process>& processes, int lastInstant);

#endif