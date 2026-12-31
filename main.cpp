#include "common.h"
#include "input.h"
#include "personA.h"
#include "personB.h"
#include "output.h"

// Read one simulation, run each requested policy, and send its result to the
// matching printer. Each policy writes its timeline and finish times into res.
int main() {
    InputData input = readInput();
    for (const Policy& policy : input.policies) {
        SimulationResult res;
        switch (policy.id) {
            case 1:
                res = runFCFS(input.processes, input.lastInstant);
                break;
            case 2:
                res = runRR(input.processes, input.lastInstant, policy.quantum);
                break;
            case 3:
                res = runSPN(input.processes, input.lastInstant);
                break;
            case 4:
                res = runSRT(input.processes, input.lastInstant);
                break;
            case 5:
                res = runHRRN(input.processes, input.lastInstant);
                break;
            case 6:
                res = runFB1(input.processes, input.lastInstant);
                break;
            case 7:
                res = runFB2i(input.processes, input.lastInstant);
                break;
            case 8:
                res = runAging(input.processes, input.lastInstant, policy.quantum);
                break;
            default:
                continue;
        }
        if (input.mode == "stats")
            printStats(policy, input.processes, res);
        else
            printTrace(policy, input.processes, res, input.lastInstant);
    }
    return 0;
}
