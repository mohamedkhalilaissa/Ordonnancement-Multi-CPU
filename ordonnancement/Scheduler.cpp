#include "Scheduler.h"

#include <algorithm>
#include <cstddef>
#include <set>
#include <stdexcept>
#include <vector>

namespace {

struct CpuState {
    bool busy;
    Processus process;
    int quantum_left;

    CpuState() : busy(false), quantum_left(0) {}
};

Processus take_next(std::vector<Processus>& ready,
                    SchedulingAlgorithm algorithm) {
    std::size_t selected_index = 0;

    if (algorithm == SchedulingAlgorithm::SJF) {
        for (std::size_t index = 1; index < ready.size(); index++) {
            if (ready[index].burst_time < ready[selected_index].burst_time) {
                selected_index = index;
            }
        }
    }

    const Processus selected = ready[selected_index];
    ready.erase(ready.begin() + selected_index);
    return selected;
}

void validate_processes(const std::vector<Processus>& processes) {
    std::set<std::string> names;

    for (std::size_t index = 0; index < processes.size(); index++) {
        if (processes[index].name.empty()) {
            throw std::invalid_argument("Process names cannot be empty.");
        }
        if (!names.insert(processes[index].name).second) {
            throw std::invalid_argument("Process names must be unique.");
        }
        if (processes[index].arrival_time < 0) {
            throw std::invalid_argument(
                "Process arrival times cannot be negative.");
        }
        if (processes[index].burst_time <= 0) {
            throw std::invalid_argument(
                "Process burst times must be greater than zero.");
        }
    }
}

} // namespace

ScheduleResult Scheduler::simulate(std::vector<Processus> processes,
                                   int cpu_count, SchedulingAlgorithm algorithm,
                                   int quantum) {
    if (cpu_count <= 0) {
        throw std::invalid_argument(
            "The number of CPUs must be greater than zero.");
    }
    if (algorithm == SchedulingAlgorithm::RR && quantum <= 0) {
        throw std::invalid_argument(
            "The Round Robin quantum must be greater than zero.");
    }

    validate_processes(processes);

    ScheduleResult result;
    result.start_time = 0;
    result.cpu_timelines.resize(static_cast<std::size_t>(cpu_count));

    if (processes.empty()) {
        return result;
    }

    std::stable_sort(processes.begin(), processes.end(),
                     [](const Processus& left, const Processus& right) {
                         return left.arrival_time < right.arrival_time;
                     });

    std::vector<Processus> ready;
    std::vector<Processus> expired_time_slices;
    std::vector<CpuState> cpus(static_cast<std::size_t>(cpu_count));

    std::size_t next_arrival = 0;
    std::size_t completed = 0;
    int current_time = processes.front().arrival_time;
    result.start_time = current_time;

    while (completed < processes.size()) {
        while (next_arrival < processes.size() &&
               processes[next_arrival].arrival_time <= current_time) {
            ready.push_back(processes[next_arrival]);
            next_arrival++;
        }

        // New arrivals are queued before processes whose RR slice expired.
        ready.insert(ready.end(), expired_time_slices.begin(),
                     expired_time_slices.end());
        expired_time_slices.clear();

        for (std::size_t cpu_index = 0; cpu_index < cpus.size(); cpu_index++) {
            CpuState& cpu = cpus[cpu_index];
            if (!cpu.busy && !ready.empty()) {
                cpu.process = take_next(ready, algorithm);
                cpu.busy = true;
                cpu.quantum_left = quantum;
            }
        }

        for (std::size_t cpu_index = 0; cpu_index < cpus.size(); cpu_index++) {
            CpuState& cpu = cpus[cpu_index];
            result.cpu_timelines[cpu_index].push_back(
                cpu.busy ? cpu.process.name : "-");

            if (!cpu.busy) {
                continue;
            }

            cpu.process.burst_time--;
            if (algorithm == SchedulingAlgorithm::RR) {
                cpu.quantum_left--;
            }

            if (cpu.process.burst_time == 0) {
                cpu.busy = false;
                completed++;
            } else if (algorithm == SchedulingAlgorithm::RR &&
                       cpu.quantum_left == 0) {
                expired_time_slices.push_back(cpu.process);
                cpu.busy = false;
            }
        }

        current_time++;
    }

    return result;
}
