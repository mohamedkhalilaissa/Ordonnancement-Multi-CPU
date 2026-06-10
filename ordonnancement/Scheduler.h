#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <string>
#include <vector>

#include "Processus.h"

enum class SchedulingAlgorithm { FCFS, SJF, RR };

struct ScheduleResult {
    int start_time;
    std::vector<std::vector<std::string>> cpu_timelines;
};

class Scheduler {
public:
    static ScheduleResult simulate(std::vector<Processus> processes,
                                   int cpu_count, SchedulingAlgorithm algorithm,
                                   int quantum = 1);
};

#endif
