#include "output.h"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Return the display name for algorithm; RR also includes its quantum.
string getName(const Policy& algorithm) {
    switch (algorithm.id) {
        case 1: return "FCFS";
        case 2: return "RR-" + to_string(algorithm.quantum);
        case 3: return "SPN";
        case 4: return "SRT";
        case 5: return "HRRN";
        case 6: return "FB-1";
        case 7: return "FB-2i";
        case 8: return "Aging";
    }
    return "";
}

// Print the timeline for algorithm using process names from p and states from result.
// lastTime is the final displayed instant; the function writes to standard output.
void printTrace(const Policy& algorithm, const vector<Process>& p,
                const SimulationResult& result, int lastTime) {
    // Print timeline header
    cout << left << setw(6) << getName(algorithm);
    for (int t = 0; t <= lastTime; t++)
        cout << t % 10 << ' ';
    cout << '\n';
    string line(6 + 2 * (lastTime + 1), '-');
    cout << line << '\n';

    // Print each process timeline
    for (int i = 0; i < (int)p.size(); i++) {
        cout << left << setw(6) << p[i].name << '|';
        for (int t = 0; t < lastTime; t++) {
            // Running (*), Ready (.), Blank (space)
            if (result.timeline[i][t] == State::Running)
                cout << '*';
            else if (result.timeline[i][t] == State::Ready)
                cout << '.';
            else
                cout << ' ';
            cout << '|';
        }
        cout << " \n";
    }
    cout << line << "\n\n";
}

// Print statistics for algorithm using process data from p and finish times from result.
// Unfinished processes have unavailable finish-based values shown as '-'.
void printStats(const Policy& algorithm, const vector<Process>& p,
                const SimulationResult& result) {
    int n = p.size();
    vector<int> turnTime(n, -1);
    vector<double> normTurn(n, -1);
    double sumT = 0;
    double sumN = 0;
    bool completed = n > 0;

    // Calculate turnaround and normalized turnaround times
    for (int i = 0; i < n; i++) {
        if (result.finishTime[i] < 0 || p[i].serviceTime <= 0 || algorithm.id == 8) {
            completed = false;
            continue;
        }
        turnTime[i] = result.finishTime[i] - p[i].arrivalTime;
        normTurn[i] = (double)turnTime[i] / p[i].serviceTime;
        sumT += turnTime[i];
        sumN += normTurn[i];
    }

    // Print process names
    cout << getName(algorithm) << '\n';
    cout << left << setw(11) << "Process" << '|';
    for (int i = 0; i < n; i++)
        cout << "  " << p[i].name << "  |";
    cout << '\n';

    // Print arrival times
    cout << left << setw(11) << "Arrival" << '|';
    for (int i = 0; i < n; i++)
        cout << right << setw(3) << p[i].arrivalTime << "  |";
    cout << '\n';

    // Print service times
    cout << left << setw(11) << "Service" << '|';
    for (int i = 0; i < n; i++) {
        if (algorithm.id == 8)
            cout << right << setw(3) << '-' << "  |";
        else
            cout << right << setw(3) << p[i].serviceTime << "  |";
    }
    cout << " Mean|\n";

    // Print finish times
    cout << left << setw(11) << "Finish" << '|';
    for (int i = 0; i < n; i++) {
        if (result.finishTime[i] < 0)
            cout << right << setw(3) << '-' << "  |";
        else
            cout << right << setw(3) << result.finishTime[i] << "  |";
    }
    cout << "-----|\n";

    // Print turnaround times and mean
    cout << left << setw(11) << "Turnaround" << '|';
    for (int i = 0; i < n; i++) {
        if (turnTime[i] < 0)
            cout << right << setw(3) << '-' << "  |";
        else
            cout << right << setw(3) << turnTime[i] << "  |";
    }
    cout << fixed << setprecision(2);
    if (completed)
        cout << right << setw(5) << sumT / n << "|\n";
    else
        cout << right << setw(5) << '-' << "|\n";

    // Print normalized turnaround times and mean
    cout << left << setw(11) << "NormTurn" << '|';
    for (int i = 0; i < n; i++) {
        if (normTurn[i] < 0)
            cout << right << setw(5) << '-' << '|';
        else
            cout << right << setw(5) << normTurn[i] << '|';
    }
    if (completed)
        cout << right << setw(5) << sumN / n << "|\n\n";
    else
        cout << right << setw(5) << '-' << "|\n\n";
}
