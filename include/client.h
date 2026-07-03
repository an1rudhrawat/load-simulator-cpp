#pragma once
#include "config.h"
#include "stats.h"
#include <netdb.h>

void runClient(
    const SimConfig& config,
    Statistics& stats,
    const addrinfo* results
);

bool sendSingleRequest(
    const SimConfig& config,
    const addrinfo* results,
    Statistics &stats
);