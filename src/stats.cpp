#include <iostream>
#include <mutex>
#include <vector>
#include <algorithm>
#include "stats.h"
#include "config.h"

void Statistics::addLatency(double latency) {
    std::lock_guard <std::mutex> lock(mutex);
    latencies.push_back(latency);
}

void Statistics::printSummary(const SimConfig& config) {
    if (latencies.empty()) {
        std::cout << "No Latency data available \n";
        return;
    }
    double minLatency = latencies[0];
    double maxLatency = latencies[0];
    double total = 0;

    for (auto iter: latencies) {
        minLatency = (minLatency < iter) ? minLatency : iter;
        maxLatency = (maxLatency > iter) ? maxLatency : iter;
        total += iter;
    }

    double average = total / latencies.size();  
    size_t totalRequest = successfulRequests + failedRequests;

    // If send request becomes 0
    double successRate = (totalRequest == 0) 
                ? (0.0)
                : ((successfulRequests) * 100.0 )/ (successfulRequests + failedRequests); 
    
    double throughput = (config.durationSeconds == 0)
                        ? (0.0)
                        : (double)successfulRequests / config.durationSeconds;

    std::cout << "\n=====Summary=====\n";
    std::cout << "Successful Requests : " << successfulRequests << '\n';
    std::cout << "Failed Requests     : " << failedRequests << '\n';
    std::cout << "Total Requests      : " << totalRequest << '\n';
    std::cout << "Success Rate        : " << successRate << "%\n\n"; 
    std::cout << "Requests            : " << latencies.size() << "ms\n";
    std::cout << "Minimum             : " << minLatency << "ms\n";
    std::cout << "Maximum             : " << maxLatency << "ms\n";
    std::cout << "Average             : " << average << "ms\n\n";
    std::cout << "Throughput          : " << throughput << "req/sec\n";
    std::cout << "\n===================\n"; 
}

void Statistics::recordSuccess(){
    std::lock_guard <std::mutex> lock(mutex);
    successfulRequests++;
}

void Statistics::recordFailure() {
    std::lock_guard <std::mutex> lock(mutex);
    failedRequests++;
}