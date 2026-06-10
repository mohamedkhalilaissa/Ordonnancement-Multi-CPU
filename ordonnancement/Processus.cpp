#include "Processus.h"

#include <cctype>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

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

std::vector<std::string> split(const std::string& line, char delimiter) {
    std::vector<std::string> values;
    std::stringstream stream(line);
    std::string value;

    while (std::getline(stream, value, delimiter)) {
        values.push_back(trim(value));
    }

    if (!line.empty() && line[line.size() - 1] == delimiter) {
        values.push_back("");
    }

    return values;
}

bool parse_integer(const std::string& value, int& result) {
    if (value.empty()) {
        return false;
    }

    try {
        std::size_t parsed_characters = 0;
        result = std::stoi(value, &parsed_characters);
        return parsed_characters == value.size();
    } catch (const std::invalid_argument&) {
        return false;
    } catch (const std::out_of_range&) {
        return false;
    }
}

} // namespace

Processus::Processus() : arrival_time(0), burst_time(0) {}

Processus::Processus(const std::string& process_name, int arrival, int burst)
    : name(process_name), arrival_time(arrival), burst_time(burst) {}

bool load_processes(const std::string& file_path,
                    std::vector<Processus>& processes,
                    std::string& error_message) {
    std::ifstream input(file_path.c_str());
    if (!input.is_open()) {
        error_message = "Unable to open process file: " + file_path;
        return false;
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(input, line)) {
        if (!trim(line).empty()) {
            lines.push_back(line);
        }
    }

    if (lines.size() != 3) {
        error_message =
            "The process file must contain exactly three non-empty lines.";
        return false;
    }

    const std::vector<std::string> names = split(lines[0], '/');
    const std::vector<std::string> arrival_values = split(lines[1], ',');
    const std::vector<std::string> burst_values = split(lines[2], ',');

    if (names.empty() || names.size() != arrival_values.size() ||
        names.size() != burst_values.size()) {
        error_message =
            "Process names, arrival times, and burst times must have the same "
            "number of values.";
        return false;
    }

    std::set<std::string> unique_names;
    std::vector<Processus> parsed_processes;
    for (std::size_t index = 0; index < names.size(); index++) {
        if (names[index].empty()) {
            error_message = "Process names cannot be empty.";
            return false;
        }
        if (!unique_names.insert(names[index]).second) {
            error_message = "Process names must be unique: " + names[index];
            return false;
        }

        int arrival_time = 0;
        int burst_time = 0;
        if (!parse_integer(arrival_values[index], arrival_time) ||
            arrival_time < 0) {
            error_message = "Invalid arrival time for " + names[index] + ".";
            return false;
        }
        if (!parse_integer(burst_values[index], burst_time) ||
            burst_time <= 0) {
            error_message = "Invalid burst time for " + names[index] + ".";
            return false;
        }

        parsed_processes.push_back(
            Processus(names[index], arrival_time, burst_time));
    }

    processes.swap(parsed_processes);
    error_message.clear();
    return true;
}
