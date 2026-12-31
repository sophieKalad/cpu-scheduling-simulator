#ifndef OUTPUT_H
#define OUTPUT_H
#include "common.h"
// Print the timeline or statistics for one policy using the supplied result.
void printTrace(const Policy& algorithm, const std::vector<Process>& p,
                const SimulationResult& result, int lastTime);
void printStats(const Policy& algorithm, const std::vector<Process>& p,
                const SimulationResult& result);
#endif
