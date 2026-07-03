#pragma once
#include <string>

struct SimConfig{
    int numClients;
    int durationSeconds;
    int requestsPerSecond;

    std::string targetHost;
    int targetPort;
};