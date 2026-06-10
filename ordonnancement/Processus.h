#ifndef PROCESSUS_H
#define PROCESSUS_H

#include <string>
#include <vector>

struct Processus {
    std::string name;
    int arrival_time;
    int burst_time;

    Processus();
    Processus(const std::string& process_name, int arrival, int burst);
};

bool load_processes(const std::string& file_path,
                    std::vector<Processus>& processes,
                    std::string& error_message);

#endif
