#include "input.h"
#include <iostream>
#include <string>
#include <sstream>

// Read the next non-empty input line into out, trimming surrounding whitespace.
// Returns false when the input stream has no more lines.
static bool nextLine(std::string&out){
    std::string line;
    while(std::getline(std::cin, line)){
        size_t first = line.find_first_not_of(" \t\r\n");
        size_t last = line.find_last_not_of(" \t\r\n");
        if(first == std::string::npos)
            continue;
        else{
            out = line.substr(first, last-first+1);
            return true;
        }
    }
    return false;
}

// Read all simulation data from standard input and return it as InputData.
// The third process field is the service time for policies 1-7 and priority for Aging.
InputData readInput(){
    InputData data;
    std::string line;
    nextLine(line);
    data.mode = line;
    std::string policy;
    nextLine(policy);
    std::stringstream ss(policy);
    std::string piece;
    // Parse each comma-separated scheduling policy and its optional quantum.
    while(std::getline(ss, piece, ',')){
        Policy p;
        size_t pos = piece.find('-');
        if(pos != std::string::npos){
            std::string sId = piece.substr(0, pos);
            std::string sQuantum = piece.substr(pos + 1);
            int id = std::stoi(sId);
            int quantum = std::stoi(sQuantum);
            p.id = id;
            p.quantum = quantum;
        }else{
            p.id = std::stoi(piece);
            p.quantum = 0;
        }
        data.policies.push_back(p);
    }
    nextLine(line);
    data.lastInstant = std::stoi(line);
    int n;
    nextLine(line);
    n = std::stoi(line);
    // Read processes in input order; this order is used to break remaining ties.
    for(int i=0; i<n; i++){
        nextLine(line);
        std::stringstream ls(line);
        std::string name, arvTime, serTime;
        std::getline(ls, name, ',');
        std::getline(ls, arvTime, ',');
        std::getline(ls, serTime, ',');
        Process pr;
        pr.name = name[0];
        pr.arrivalTime = std::stoi(arvTime);
        pr.serviceTime = std::stoi(serTime);
        pr.initialPriority = std::stoi(serTime);
        data.processes.push_back(pr);
    }
    return data;
}