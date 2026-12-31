#include "personA.h"
#include <queue>

// FCFS: run the arrived unfinished process with the earliest arrival time.
// Parameters: processes and lastInstant. Updates timeline and finishTime.
// Equal arrival times keep input order.
SimulationResult runFCFS(const std::vector<Process>& processes, int lastInstant){
    SimulationResult res;
    int n = processes.size();
    res.timeline.assign(n, std::vector<State>(lastInstant, State::Blank));
    res.finishTime.assign(n,-1);
    std::vector<int> left(n);
    for(int i = 0; i < n; i++){
        left[i] = processes[i].serviceTime;
    }
    for(int t = 0; t < lastInstant; t++){
        // Select the earliest-arrived process that still needs CPU time.
        int first = -1;
        for(int i = 0; i < n; i++){
            if(processes[i].arrivalTime <= t && left[i] > 0 && (first == -1 || processes[i].arrivalTime < processes[first].arrivalTime)){
                first = i;
            }
        }
        for(int i = 0; i < n; i++){
            if(i == first){
                res.timeline[i][t] = State::Running;
            }else if(processes[i].arrivalTime <= t && left[i] > 0){
                res.timeline[i][t] = State::Ready;
            }
        }
        if(first != -1){
            left[first]--;
            if(left[first] == 0)
                res.finishTime[first] = t+1;
        }
    }
    return res;
}

// RR: run processes in FIFO order for at most quantum time units.
// Parameters: processes, lastInstant, and quantum. Updates timeline and finishTime.
// New arrivals are enqueued before the process whose quantum just expired.
SimulationResult runRR(const std::vector<Process>& processes, int lastInstant, int quantum){
    SimulationResult res;
    int n = processes.size();
    res.timeline.assign(n, std::vector<State>(lastInstant, State::Blank));
    res.finishTime.assign(n,-1);
    std::vector<int> left(n);
    std::queue<int>turn;
    int running = -1;
    int used = 0;
    int didntFinish = -1;
    for(int i = 0; i < n; i++){
        left[i] = processes[i].serviceTime;
    }
    for(int t=0; t < lastInstant; t++){
        // Add new arrivals first, preserving their input order.
        for(int i = 0; i < n; i++){
            if(processes[i].arrivalTime == t){
                turn.push(i);
            }
        }
        // Put the preempted process at the back after the new arrivals.
        if(didntFinish != -1){
            turn.push(didntFinish);
            didntFinish = -1;
        }
        if(running == -1 && !turn.empty()){
            running = turn.front();
            turn.pop();
            used = 0;
        }
        for(int i = 0; i < n; i++){
            if(i == running){
                res.timeline[i][t] = State::Running;
            }else if(processes[i].arrivalTime <= t && left[i] > 0){
                res.timeline[i][t] = State::Ready;
            }
        }
        if(running != -1){
            left[running]--;
            used++;
            if(left[running] == 0){
                res.finishTime[running] = t+1;
                running = -1;
            }else if(used == quantum){
                didntFinish = running;
                running = -1;
            }
        }
    }
    return res;
}

// SPN: when the CPU is free, choose the ready process with the shortest
// original service time. Parameters: processes and lastInstant. Updates timeline
// and finishTime. Ties go to the earlier arrival, then input order.
SimulationResult runSPN(const std::vector<Process>& processes, int lastInstant){
    SimulationResult res;
    int n = processes.size();
    res.timeline.assign(n, std::vector<State>(lastInstant, State::Blank));
    res.finishTime.assign(n,-1);
    std::vector<int> left(n);
    for(int i = 0; i < n; i++){
        left[i] = processes[i].serviceTime;
    }
    int running = -1;
    for(int t = 0; t < lastInstant; t++){
        // Select a new process only when the previous one has finished.
        if(running == -1){
            for(int i = 0; i < n; i++){
                if(processes[i].arrivalTime <= t && left[i] > 0 && (running == -1 || processes[i].serviceTime < processes[running].serviceTime || (processes[i].serviceTime == processes[running].serviceTime && processes[i].arrivalTime < processes[running].arrivalTime)))
                    running = i;
            }
        }
        for(int i = 0; i < n; i++){
            if(i == running){
                res.timeline[i][t] = State::Running;
            }else if(processes[i].arrivalTime <= t && left[i] > 0){
                res.timeline[i][t] = State::Ready;
            }
        }
        if(running != -1){
            left[running]--;
            if(left[running] == 0){
                res.finishTime[running] = t+1;
                running = -1;
            }
        }
    }    
    return res;
}

// SRT: at every time unit, run the ready process with the least remaining
// service time. Parameters: processes and lastInstant. Updates timeline and
// finishTime. A tie keeps the current process; otherwise input order wins.
SimulationResult runSRT(const std::vector<Process>& processes, int lastInstant){
    SimulationResult res;
    int n = processes.size();
    res.timeline.assign(n, std::vector<State>(lastInstant, State::Blank));
    res.finishTime.assign(n,-1);
    std::vector<int> left(n);
    for(int i = 0; i < n; i++){
        left[i] = processes[i].serviceTime;
    }
    int running = -1;
    for(int t = 0; t < lastInstant; t++){
        // Preempt only when another ready process has strictly less time left.
        for(int i = 0; i < n; i++){
            if((running == -1 || left[i] < left[running]) && left[i] > 0 && processes[i].arrivalTime <= t)
                running = i;
        }
        for(int i = 0; i < n; i++){
            if(i == running){
                res.timeline[i][t] = State::Running;
            }else if(processes[i].arrivalTime <= t && left[i] > 0){
                res.timeline[i][t] = State::Ready;
            }
        }
        if(running != -1){
            left[running]--;
            if(left[running] == 0){
                res.finishTime[running] = t+1;
                running = -1;
            }
        }
    }        
    return res;
}