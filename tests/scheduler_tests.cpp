#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Processus.h"
#include "Scheduler.h"

namespace {

int failure_count = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        failure_count++;
    }
}

void expect_timeline(const ScheduleResult& result,
                     const std::vector<std::vector<std::string>>& expected,
                     const std::string& test_name) {
    expect(result.cpu_timelines == expected, test_name);
}

void test_fcfs_two_cpus() {
    std::vector<Processus> processes;
    processes.push_back(Processus("P1", 0, 3));
    processes.push_back(Processus("P2", 1, 6));
    processes.push_back(Processus("P3", 4, 4));
    processes.push_back(Processus("P4", 6, 2));

    const ScheduleResult result =
        Scheduler::simulate(processes, 2, SchedulingAlgorithm::FCFS);

    std::vector<std::vector<std::string>> expected(2);
    expected[0] = {"P1", "P1", "P1", "-", "P3", "P3", "P3", "P3", "-"};
    expected[1] = {"-", "P2", "P2", "P2", "P2", "P2", "P2", "P4", "P4"};
    expect_timeline(result, expected, "FCFS schedules two CPUs correctly");
}

void test_sjf_two_cpus() {
    std::vector<Processus> processes;
    processes.push_back(Processus("P1", 0, 5));
    processes.push_back(Processus("P2", 0, 1));
    processes.push_back(Processus("P3", 0, 3));
    processes.push_back(Processus("P4", 0, 2));

    const ScheduleResult result =
        Scheduler::simulate(processes, 2, SchedulingAlgorithm::SJF);

    std::vector<std::vector<std::string>> expected(2);
    expected[0] = {"P2", "P3", "P3", "P3", "-", "-", "-"};
    expected[1] = {"P4", "P4", "P1", "P1", "P1", "P1", "P1"};
    expect_timeline(result, expected, "SJF schedules two CPUs correctly");
}

void test_round_robin_two_cpus() {
    std::vector<Processus> processes;
    processes.push_back(Processus("P1", 0, 4));
    processes.push_back(Processus("P2", 0, 4));
    processes.push_back(Processus("P3", 0, 2));

    const ScheduleResult result =
        Scheduler::simulate(processes, 2, SchedulingAlgorithm::RR, 2);

    std::vector<std::vector<std::string>> expected(2);
    expected[0] = {"P1", "P1", "P3", "P3", "P2", "P2"};
    expected[1] = {"P2", "P2", "P1", "P1", "-", "-"};
    expect_timeline(result, expected,
                    "Round Robin schedules two CPUs correctly");
}

void test_idle_time_and_start_time() {
    std::vector<Processus> processes;
    processes.push_back(Processus("A", 2, 1));
    processes.push_back(Processus("B", 4, 1));

    const ScheduleResult result =
        Scheduler::simulate(processes, 1, SchedulingAlgorithm::FCFS);

    expect(result.start_time == 2, "Timeline starts at the first arrival");
    expect_timeline(result, {{"A", "-", "B"}},
                    "Idle time between arrivals is represented");
}

void test_invalid_scheduler_arguments() {
    bool cpu_error = false;
    try {
        Scheduler::simulate(std::vector<Processus>(), 0,
                            SchedulingAlgorithm::FCFS);
    } catch (const std::invalid_argument&) {
        cpu_error = true;
    }
    expect(cpu_error, "Zero CPUs are rejected");

    bool quantum_error = false;
    try {
        Scheduler::simulate(std::vector<Processus>(), 1,
                            SchedulingAlgorithm::RR, 0);
    } catch (const std::invalid_argument&) {
        quantum_error = true;
    }
    expect(quantum_error, "A zero Round Robin quantum is rejected");

    std::vector<Processus> duplicates;
    duplicates.push_back(Processus("P1", 0, 1));
    duplicates.push_back(Processus("P1", 1, 1));
    bool duplicate_error = false;
    try {
        Scheduler::simulate(duplicates, 1, SchedulingAlgorithm::FCFS);
    } catch (const std::invalid_argument&) {
        duplicate_error = true;
    }
    expect(duplicate_error, "Duplicate process names are rejected");
}

void write_file(const std::string& path, const std::string& contents) {
    std::ofstream output(path.c_str());
    output << contents;
}

void test_process_file_parser() {
    const std::string valid_path = "valid_processes_test.txt";
    const std::string invalid_path = "invalid_processes_test.txt";
    const std::string invalid_integer_path = "invalid_integer_test.txt";

    write_file(valid_path, "Alpha / Beta\n0, 2\n3, 1\n");
    write_file(invalid_path, "Alpha / Beta\n0\n3, 1\n");
    write_file(invalid_integer_path, "Alpha\nnot-a-number\n3\n");

    std::vector<Processus> processes;
    std::string error_message;
    expect(load_processes(valid_path, processes, error_message),
           "A valid process file is accepted");
    expect(processes.size() == 2, "The parser loads every process");
    expect(processes.size() == 2 && processes[0].name == "Alpha" &&
               processes[1].arrival_time == 2 && processes[1].burst_time == 1,
           "The parser trims and maps process values");

    processes.clear();
    expect(!load_processes(invalid_path, processes, error_message),
           "Mismatched process columns are rejected");
    expect(!error_message.empty(), "Parser failures include an explanation");

    processes.clear();
    expect(!load_processes(invalid_integer_path, processes, error_message),
           "Non-numeric process values are rejected");

    std::remove(valid_path.c_str());
    std::remove(invalid_path.c_str());
    std::remove(invalid_integer_path.c_str());
}

} // namespace

int main() {
    test_fcfs_two_cpus();
    test_sjf_two_cpus();
    test_round_robin_two_cpus();
    test_idle_time_and_start_time();
    test_invalid_scheduler_arguments();
    test_process_file_parser();

    if (failure_count != 0) {
        std::cerr << failure_count << " test(s) failed.\n";
        return 1;
    }

    std::cout << "All scheduler tests passed.\n";
    return 0;
}
