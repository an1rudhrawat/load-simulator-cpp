#include <iostream>
#include "client.h"
#include <chrono>
#include <string>
#include <thread>
#include <random>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <cstdio>



bool sendSingleRequest(
    const SimConfig& config,
    const addrinfo* results,
    Statistics& stats
) 
{
    auto start = std::chrono::steady_clock::now();

    // Creating Socket    
    int sock = -1;
    for(const addrinfo* p = results; p != nullptr; p = p ->ai_next) {
        sock = socket(
            p -> ai_family,
            p -> ai_socktype,
            p -> ai_protocol
        );
        // sock creation fails
        if (sock < 0) {
            perror("sock : ");
            continue;
        }

        if (connect(
            sock,
            p -> ai_addr,
            p -> ai_addrlen
        ) == 0) break;

        close(sock);
        sock = -1;
    }
    if (sock == -1) {
        std::cerr << "\nCould not connect\n";
        stats.recordFailure();
        return false;
    }

    // Sending Request
    std::string request = 
        "GET / HTTP/1.1\r\n"
        "Host: " + config.targetHost + "\r\n"
        "Connection: close\r\n"
        "\r\n";
    size_t totalSent = 0;

    while(totalSent < request.size()) { // Ensuring all data is sent
        ssize_t bytesSent = send(
            sock,
            request.c_str() + totalSent,
            request.size() - totalSent,
            0
        );

        if(bytesSent < 0) {
            perror("send : ");
            close(sock);
            stats.recordFailure();
            return false;
        }
        totalSent += bytesSent;
    }

    // Receiving Data

    char buffer[1024];
    ssize_t bytesReceived;
    size_t totalBytesReceived = 0;

    while((bytesReceived = recv(
            sock,
            buffer,
            sizeof(buffer),
            0
    )) > 0) {
        // Can add size_t to ssize_t as its is ensure to always be postivie
        totalBytesReceived += bytesReceived;
    }

    if(bytesReceived < 0) {
        perror("recv : ");
        close(sock);
        stats.recordFailure();
        return false;
    }
    close(sock);

    // Calculation time and adding to the Stats
    auto end = std::chrono::steady_clock::now();
    auto latency = std::chrono::duration <double, std::milli> (end - start);
    stats.addLatency(latency.count());
    stats.recordSuccess();
    return true;

}


void runClient(const SimConfig& config, Statistics &stats, const addrinfo* results) {

    // 0 requests to be sent hence 0
    if(config.requestsPerSecond == 0) return;
    
    // Measuring the time of the entire thread
    auto benchmarkStart = std::chrono::steady_clock::now();

    double intervalSeconds = 1.0/config.requestsPerSecond;
    auto interval = std::chrono::duration <double> (intervalSeconds);
    while (true) {
        // start of the current iteration
        auto iterationStart = std::chrono::steady_clock::now();

        // used to time since starting the test
        auto now = std::chrono::steady_clock::now();
        auto elapsedTest = std::chrono::duration <double> (now - benchmarkStart);

        // If elapsed time is greater than duration means end of test
        if(elapsedTest.count() >= config.durationSeconds) break;
        sendSingleRequest(config, results, stats);

        // end of current iteration
        auto iterationEnd = std::chrono::steady_clock::now();

        // if needed we can rate limit here
        auto elapsedInterval = iterationEnd - iterationStart;
        if(elapsedInterval < interval) {
            std::this_thread::sleep_for(
                interval - elapsedInterval
            );
        }
    }
}
