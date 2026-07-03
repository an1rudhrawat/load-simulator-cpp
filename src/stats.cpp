#include <iostream>
#include <mutex>
#include <vector>
#include <algorithm>
#include "stats.h"
#include "config.h"
#include <cmath>
#include <iomanip>  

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

    // To find the mean, max and minimum latency
    for (double latency: latencies) {
        minLatency = std::min(minLatency, latency);
        maxLatency = std::max(maxLatency, latency);
        total += latency;
    }

    double average = total / latencies.size();  
    size_t totalRequest = successfulRequests + failedRequests;

    //Finding std dev
    double stdDev = standardDeviation(average);   

    // If send request becomes 0
    double successRate = (totalRequest == 0) 
                ? (0.0)
                : ((successfulRequests) * 100.0 )/ (successfulRequests + failedRequests); 
    
    double throughput = (config.durationSeconds == 0)
                        ? (0.0)
                        : (double)successfulRequests / config.durationSeconds;

    // Fixing output to two decimal points
    std::cout << std::fixed << std::setprecision(2);
    
    std::cout << "\n=====Load Test Summary=====\n\n\n";

    std::cout << "Requests\n";
    std::cout << "----------\n";
    std::cout << "Successful Requests : " << successfulRequests << '\n';
    std::cout << "Failed Requests     : " << failedRequests << '\n';
    std::cout << "Total Requests      : " << totalRequest << '\n';
    std::cout << "Success Rate        : " << successRate << " %\n\n";

    std::cout << "Latency\n";
    std::cout << "----------\n";
    std::cout << "Minimum             : " << minLatency << " ms\n";
    std::cout << "Maximum             : " << maxLatency << " ms\n";
    std::cout << "Average             : " << average << " ms\n";
    std::cout << "Median              : " << percentile(50.0) << " ms\n";
    std::cout << "P90                 : " << percentile(90.0) << " ms\n";
    std::cout << "P95                 : " << percentile(95.0) << " ms\n";
    std::cout << "P99                 : " << percentile(99.0) << " ms\n";
    std::cout << "Standard Deviation  : " << stdDev << " ms\n\n";

    std::cout << "Performance\n";
    std::cout << "----------\n";
    std::cout << "Throughput          : " << throughput << " req/sec\n";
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

double Statistics::percentile(double p) const {
    std::lock_guard <std::mutex> lock(mutex);
    auto sorted = latencies;

    if(sorted.empty()) return 0.0;
    std::sort(sorted.begin(), sorted.end());

    size_t size = sorted.size();

    // Finding the position of the numbers for percentile
    // Using Linear Interpolation to find the value of percentile
    double position = (size - 1) * (p / 100.0);
    size_t lower = std::floor(position);
    size_t upper = std::ceil(position);

    double fraction = position - lower;

    return sorted[lower] + fraction * (sorted[upper] - sorted[lower]);
}


double Statistics::standardDeviation(double average) const {
    std::lock_guard <std::mutex> lock(mutex);

    if(latencies.empty()) return 0.0;

    // Finding the std deviation
    double varianceSum = 0.0;
    for (double latency : latencies) {
        double difference = latency - average;
        varianceSum += difference * difference;
    }
    double variance = varianceSum / latencies.size();

    return std::sqrt(variance);
}