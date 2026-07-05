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
#include "socket.h"


namespace
{
    size_t findHeaderEnd(const std::string &response) {
        return response.find("\r\n\r\n");
    }

    size_t getContentLength(const std::string &headers) {
        const std::string header = "Content-Length:";

        // find position of content-length
        size_t pos = headers.find(header);

        if(pos == std::string::npos) return 0;

        // Moving pointer past header length
        pos += header.length();

        // skipping ' '
        while(pos < header.size() && headers[pos] == ' ') ++pos;

        size_t length = 0;
        while(pos < header.size() && headers[pos] >= '0' && headers[pos] <= '9') {
            length = length * 10 + (headers[pos] - '0');
            ++pos;
        }
        return length;
    }
}


bool sendSingleRequest(
    const SimConfig& config,
    const addrinfo* results,
    Statistics& stats
) 
{
    auto start = std::chrono::steady_clock::now();

    // Creating Socket    
    Socket sock;
    for(const addrinfo* p = results; p != nullptr; p = p ->ai_next) {
        if(!sock.create(
            p -> ai_family,
            p -> ai_socktype,
            p -> ai_protocol
        )) continue;
        // sock creation fails
        if (sock.fd() < 0) {
            perror("sock : ");
            continue;
        }

        if (connect(
            sock.fd(),
            p -> ai_addr,
            p -> ai_addrlen
        ) == 0) break;
    }
    if (sock.fd() == -1) {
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
            sock.fd(),
            request.c_str() + totalSent,
            request.size() - totalSent,
            0
        );

        if(bytesSent < 0) {
            perror("send : ");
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
            sock.fd(),
            buffer,
            sizeof(buffer),
            0
    )) > 0) {
        totalBytesReceived += bytesReceived;
    }

    if(bytesReceived < 0) {
        perror("recv : ");
        stats.recordFailure();
        return false;
    }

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
