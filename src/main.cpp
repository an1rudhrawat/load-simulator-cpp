#include <iostream>
#include <thread>
#include <vector>
#include "config.h"
#include "client.h"
#include <string>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <cstdio>


int main() {
    SimConfig config{
        2,
        5,
        2,
        "example.com",
        80
    };

    // DNS Resoultion

    addrinfo hints {};
    addrinfo *results = nullptr;

    hints.ai_protocol = 0;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_family = AF_UNSPEC;

    std::string port = std::to_string(config.targetPort);

    int status = getaddrinfo(
        config.targetHost.c_str(),
        port.c_str(),
        &hints,
        &results
    );

    if (status != 0) {
        std::cerr << "\nStatus Failed\n";
        return 0;
    }

    // Creating Threads

    Statistics stats;
    std::vector <std::thread> threads;


    for (int i = 0; i < config.numClients; i++) {
        threads.emplace_back(runClient, std::cref(config), std::ref(stats), results);
    }

    for (std::thread &t : threads) {
        t.join();
    }
    freeaddrinfo(results);
    stats.printSummary(config);
}