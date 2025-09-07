#pragma once
#include <mutex>
#include <vector>

struct Metrics {
    double index_build_time_ms = 0.0;
    std::vector<double> query_times_ms;
    size_t peak_memory_kb = 0;

    std::mutex mtx;
    void add_query_time(double ms) {
        std::lock_guard<std::mutex> lock(mtx);
        query_times_ms.push_back(ms);
    }
    double average_query_time() const {
        double sum = 0;
        for (double t : query_times_ms) sum += t;
        return query_times_ms.empty() ? 0.0 : sum / query_times_ms.size();
    }
};

extern Metrics metrics;
