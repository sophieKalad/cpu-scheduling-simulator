#include "personB.h"
#include <queue>
#include <cmath>
using namespace std;

// HRRN: choose the ready process with the largest response ratio.
// Parameters: processes and lastInstant. Updates timeline and finishTime.
// Ties go to the earlier arrival; equal arrivals keep input order.
SimulationResult runHRRN(const vector<Process>& processes, int lastInstant) {
    int n = processes.size();
    int current = -1;
    SimulationResult result;
    result.timeline.assign(n, vector<State>(lastInstant, State::Blank));
    result.finishTime.assign(n, -1);

    // Initialize remaining time
    vector<int> remainingTime(n);
    for (int i = 0; i < n; i++)
        remainingTime[i] = processes[i].serviceTime;

    for (int t = 0; t < lastInstant; t++) {
        // Select the highest response ratio when the CPU is free
        if (current == -1) {
            double maxRatio = -1;
            for (int i = 0; i < n; i++) {
                if (processes[i].arrivalTime <= t && remainingTime[i] > 0) {
                    int waitingTime = t - processes[i].arrivalTime;
                    double ratio = 1.0 + (double)waitingTime / processes[i].serviceTime;
                    // On a tie, prefer the earlier arrival
                    if (ratio > maxRatio || (ratio == maxRatio &&
                        processes[i].arrivalTime < processes[current].arrivalTime)) {
                        maxRatio = ratio;
                        current = i;
                    }
                }
            }
        }

        // Update timeline
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= t && remainingTime[i] > 0)
                result.timeline[i][t] = (i == current) ? State::Running : State::Ready;
        }

        // Check if the process has finished
        if (current != -1) {
            remainingTime[current]--;
            if (remainingTime[current] == 0) {
                result.finishTime[current] = t + 1;
                current = -1;
            }
        }
    }
    return result;
}

// FB-1: each queue uses a one-unit quantum.
// Parameters: processes and lastInstant. Updates timeline and finishTime.
// New arrivals enter the top queue before the previous process is requeued.
SimulationResult runFB1(const vector<Process>& processes, int lastInstant) {
    int n = processes.size();
    int current = -1;
    SimulationResult result;
    result.timeline.assign(n, vector<State>(lastInstant, State::Blank));
    result.finishTime.assign(n, -1);
    vector<int> remainingTime(n);
    vector<int> level(n, 0);
    vector<queue<int>> readyQueues(1);
    for (int i = 0; i < n; i++)
        remainingTime[i] = processes[i].serviceTime;

    for (int t = 0; t < lastInstant; t++) {
        // Add newly arrived processes to the highest queue
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime == t && remainingTime[i] > 0)
                readyQueues[0].push(i);
        }

        if (current != -1 && remainingTime[current] > 0) {
            // Move down only if another process is waiting
            bool hasWaiting = false;
            for (int i = 0; i < (int)readyQueues.size(); i++) {
                if (!readyQueues[i].empty()) {
                    hasWaiting = true;
                    break;
                }
            }
            if (hasWaiting)
                level[current]++;
            if (level[current] == (int)readyQueues.size())
                readyQueues.push_back(queue<int>());
            readyQueues[level[current]].push(current);
        }
        current = -1;

        // Select from the highest priority queue
        for (int i = 0; i < (int)readyQueues.size(); i++) {
            if (!readyQueues[i].empty()) {
                current = readyQueues[i].front();
                readyQueues[i].pop();
                break;
            }
        }

        // Update timeline and remaining time
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= t && remainingTime[i] > 0)
                result.timeline[i][t] = (i == current) ? State::Running : State::Ready;
        }
        if (current != -1) {
            remainingTime[current]--;
            if (remainingTime[current] == 0)
                result.finishTime[current] = t + 1;
        }
    }
    return result;
}

// FB-2i: queue i uses a quantum of 2^i time units.
// Parameters: processes and lastInstant. Updates timeline and finishTime.
// New arrivals enter the top queue before an expired process is requeued.
SimulationResult runFB2i(const vector<Process>& processes, int lastInstant) {
    int n = processes.size();
    int current = -1;
    int q = 0;
    SimulationResult result;
    result.timeline.assign(n, vector<State>(lastInstant, State::Blank));
    result.finishTime.assign(n, -1);
    vector<int> remainingTime(n);
    vector<int> level(n, 0);
    vector<queue<int>> readyQueues(1);
    for (int i = 0; i < n; i++)
        remainingTime[i] = processes[i].serviceTime;

    for (int t = 0; t < lastInstant; t++) {
        // Add newly arrived processes
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime == t && remainingTime[i] > 0)
                readyQueues[0].push(i);
        }

        // Reschedule when the quantum expires or the process finishes
        if (current == -1 || remainingTime[current] == 0 || q == 0) {
            if (current != -1 && remainingTime[current] > 0) {
                bool hasWaiting = false;
                for (int i = 0; i < (int)readyQueues.size(); i++) {
                    if (!readyQueues[i].empty()) {
                        hasWaiting = true;
                        break;
                    }
                }
                // Move down only if another process is waiting
                if (hasWaiting)
                    level[current]++;
                if (level[current] == (int)readyQueues.size())
                    readyQueues.push_back(queue<int>());
                readyQueues[level[current]].push(current);
            }
            current = -1;
            // Select next process
            for (int i = 0; i < (int)readyQueues.size(); i++) {
                if (!readyQueues[i].empty()) {
                    current = readyQueues[i].front();
                    readyQueues[i].pop();
                    break;
                }
            }
            // Calculate quantum for the current queue
            if (current != -1)
                q = (int)pow(2, level[current]);
        }

        // Update timeline, remaining time and quantum
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= t && remainingTime[i] > 0)
                result.timeline[i][t] = (i == current) ? State::Running : State::Ready;
        }
        if (current != -1) {
            remainingTime[current]--;
            q--;
            if (remainingTime[current] == 0)
                result.finishTime[current] = t + 1;
        }
    }
    return result;
}

// Aging: reset the running process to its original priority, increase every
// ready process priority by one, then select the highest-priority eligible process.
// Parameters: processes, lastInstant, and quantum. Updates the timeline.
// Equal priorities are served round-robin in ready-list order.
SimulationResult runAging(const vector<Process>& processes, int lastInstant, int quantum) {
    int n = processes.size();
    int current = -1;
    int q = 0;
    SimulationResult result;
    result.timeline.assign(n, vector<State>(lastInstant, State::Blank));
    result.finishTime.assign(n, -1);
    vector<int> priority(n);
    vector<int> ready;
    // Initialize process priorities
    for (int i = 0; i < n; i++)
        priority[i] = processes[i].initialPriority;

    for (int t = 0; t < lastInstant; t++) {
        // Add newly arrived processes
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime == t)
                ready.push_back(i);
        }

        if (current == -1 || q == 0) {
            // Reset current process priority
            if (current != -1)
                priority[current] = processes[current].initialPriority;
            // Increase ready process priorities by 1
            for (int i : ready)
                priority[i]++;
            // Put the previous process at the back for round-robin ties
            if (current != -1)
                ready.push_back(current);
            current = -1;
            // Select the highest priority process
            if (!ready.empty()) {
                int best = 0;
                for (int i = 1; i < (int)ready.size(); i++) {
                    if (priority[ready[i]] > priority[ready[best]])
                        best = i;
                }
                current = ready[best];
                ready.erase(ready.begin() + best);
                q = quantum;
            }
        }

        // Update timeline and quantum
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= t)
                result.timeline[i][t] = (i == current) ? State::Running : State::Ready;
        }
        if (current != -1)
            q--;
    }
    return result;
}
