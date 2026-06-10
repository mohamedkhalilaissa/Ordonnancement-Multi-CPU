#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Processus.h"
#include "Scheduler.h"

namespace {

std::string trim(const std::string& value) {
    std::string::size_type first = 0;
    while (first < value.size() &&
           std::isspace(static_cast<unsigned char>(value[first]))) {
        first++;
    }

    std::string::size_type last = value.size();
    while (last > first &&
           std::isspace(static_cast<unsigned char>(value[last - 1]))) {
        last--;
    }

    return value.substr(first, last - first);
}

std::string uppercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char character) {
                       return static_cast<char>(std::toupper(character));
                   });
    return value;
}

bool parse_algorithm(const std::string& value, SchedulingAlgorithm& algorithm) {
    const std::string normalized = uppercase(trim(value));
    if (normalized == "FCFS") {
        algorithm = SchedulingAlgorithm::FCFS;
        return true;
    }
    if (normalized == "SJF") {
        algorithm = SchedulingAlgorithm::SJF;
        return true;
    }
    if (normalized == "RR") {
        algorithm = SchedulingAlgorithm::RR;
        return true;
    }
    return false;
}

bool parse_positive_integer(const std::string& value, int& result) {
    const std::string normalized = trim(value);
    if (normalized.empty()) {
        return false;
    }

    try {
        std::size_t parsed_characters = 0;
        result = std::stoi(normalized, &parsed_characters);
        return parsed_characters == normalized.size() && result > 0;
    } catch (const std::invalid_argument&) {
        return false;
    } catch (const std::out_of_range&) {
        return false;
    }
}

void print_usage(const char* executable_name) {
    std::cout << "Usage:\n"
              << "  " << executable_name
              << " <FCFS|SJF> <process-file> <cpu-count>\n"
              << "  " << executable_name
              << " RR <process-file> <cpu-count> <quantum>\n"
              << "  " << executable_name
              << "              (interactive mode)\n";
}

void print_schedule(const ScheduleResult& result) {
    const std::size_t slot_count =
        result.cpu_timelines.empty() ? 0 : result.cpu_timelines[0].size();
    std::size_t cell_width = 4;

    if (slot_count > 0) {
        const int end_time =
            result.start_time + static_cast<int>(slot_count) - 1;
        cell_width = std::max(cell_width, std::to_string(end_time).size() + 1);
    }

    for (std::size_t cpu = 0; cpu < result.cpu_timelines.size(); cpu++) {
        for (std::size_t slot = 0; slot < result.cpu_timelines[cpu].size();
             slot++) {
            cell_width = std::max(cell_width,
                                  result.cpu_timelines[cpu][slot].size() + 1);
        }
    }

    std::cout << "\nEach column represents one unit of execution time.\n";
    std::cout << std::left << std::setw(8) << "Time";
    for (std::size_t slot = 0; slot < slot_count; slot++) {
        std::cout << std::setw(static_cast<int>(cell_width))
                  << result.start_time + static_cast<int>(slot);
    }
    std::cout << '\n';

    for (std::size_t cpu = 0; cpu < result.cpu_timelines.size(); cpu++) {
        std::cout << std::left << std::setw(8)
                  << ("CPU " + std::to_string(cpu + 1));
        for (std::size_t slot = 0; slot < result.cpu_timelines[cpu].size();
             slot++) {
            std::cout << std::setw(static_cast<int>(cell_width))
                      << result.cpu_timelines[cpu][slot];
        }
        std::cout << '\n';
    }
}

int run_simulation(const std::string& algorithm_text,
                   const std::string& file_path,
                   const std::string& cpu_count_text,
                   const std::string& quantum_text) {
    SchedulingAlgorithm algorithm = SchedulingAlgorithm::FCFS;
    if (!parse_algorithm(algorithm_text, algorithm)) {
        std::cerr << "Unknown scheduling algorithm: " << algorithm_text << '\n';
        return EXIT_FAILURE;
    }

    int cpu_count = 0;
    if (!parse_positive_integer(cpu_count_text, cpu_count)) {
        std::cerr << "The number of CPUs must be a positive integer.\n";
        return EXIT_FAILURE;
    }

    int quantum = 1;
    if (algorithm == SchedulingAlgorithm::RR &&
        !parse_positive_integer(quantum_text, quantum)) {
        std::cerr << "The Round Robin quantum must be a positive integer.\n";
        return EXIT_FAILURE;
    }

    std::vector<Processus> processes;
    std::string error_message;
    if (!load_processes(file_path, processes, error_message)) {
        std::cerr << error_message << '\n';
        return EXIT_FAILURE;
    }

    try {
        const ScheduleResult result =
            Scheduler::simulate(processes, cpu_count, algorithm, quantum);
        print_schedule(result);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

int run_interactive() {
    std::string algorithm;
    std::string file_path;
    std::string cpu_count;
    std::string quantum = "1";

    std::cout << "Scheduling algorithm (FCFS, SJF, or RR): ";
    if (!std::getline(std::cin, algorithm)) {
        return EXIT_FAILURE;
    }

    std::cout << "Process file: ";
    if (!std::getline(std::cin, file_path)) {
        return EXIT_FAILURE;
    }

    std::cout << "Number of CPUs: ";
    if (!std::getline(std::cin, cpu_count)) {
        return EXIT_FAILURE;
    }

    if (uppercase(trim(algorithm)) == "RR") {
        std::cout << "Quantum: ";
        if (!std::getline(std::cin, quantum)) {
            return EXIT_FAILURE;
        }
    }

    return run_simulation(algorithm, file_path, cpu_count, quantum);
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc == 1) {
        return run_interactive();
    }

    if (argc == 2 &&
        (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
        print_usage(argv[0]);
        return EXIT_SUCCESS;
    }

    if (argc == 4) {
        if (uppercase(argv[1]) == "RR") {
            std::cerr << "Round Robin requires a quantum.\n";
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
        return run_simulation(argv[1], argv[2], argv[3], "1");
    }

    if (argc == 5) {
        if (uppercase(argv[1]) != "RR") {
            std::cerr << "Only Round Robin accepts a quantum.\n";
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
        return run_simulation(argv[1], argv[2], argv[3], argv[4]);
    }

    print_usage(argv[0]);
    return EXIT_FAILURE;
}
