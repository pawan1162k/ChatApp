#pragma once

#include <unistd.h>
#include <utility>

class Socket {
public:
    // Takes ownership of a descriptor returned by socket() or accept().
    explicit Socket(int fd) noexcept : fd_(fd) {}

    ~Socket() {
        if (fd_ >= 0) {
            ::close(fd_);
        }
    }

    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    Socket(Socket&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}

    Socket& operator=(Socket&& other) noexcept {
        Socket incoming(std::move(other));
        std::swap(fd_, incoming.fd_);
        return *this;
    }

    // Borrow the descriptor without taking ownership.
    int get() const noexcept { return fd_; }

private:
    int fd_;
};
