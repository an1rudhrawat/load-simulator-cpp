#pragma once

#include <iostream>
#include <mutex>
#include <vector>
#include "config.h"

class Statistics{
    
    private:
        std::vector <double> latencies;
        mutable std::mutex mutex;
        size_t successfulRequests = 0;
        size_t failedRequests = 0;
    
    public:
        void addLatency(double latency);

        void printSummary(const SimConfig& config);

        void recordSuccess();

        void recordFailure();

        double percentile(double p) const;

        double standardDeviation(double average) const;
};