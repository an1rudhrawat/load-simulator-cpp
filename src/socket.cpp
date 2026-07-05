#include "socket.h"
#include <unistd.h>
#include <sys/socket.h>

Socket::~Socket() {
    if (fd_ != -1) {
        close(fd_);
    }
}

bool Socket::create(int domain, int type, int protocol) {

    // If create is called again, we simply close the original
    // fd first to ensure leaks and resources are not exhausted
    if (fd_ != -1) {
        close(fd_); 
    }

    fd_ = socket(
        domain,
        type,
        protocol
    );

    return fd_ != 1;
}  

int Socket::fd() const {
    return fd_;
}