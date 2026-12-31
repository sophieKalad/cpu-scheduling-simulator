#ifndef PERSONB_H
#define PERSONB_H
#include "common.h"
// Each function returns a SimulationResult containing timeline and finish times.
SimulationResult runHRRN(const std::vector<Process>& processes, int lastInstant);
SimulationResult runFB1(const std::vector<Process>& processes, int lastInstant);
SimulationResult runFB2i(const std::vector<Process>& processes, int lastInstant);
SimulationResult runAging(const std::vector<Process>& processes, int lastInstant, int quantum);
#endif
