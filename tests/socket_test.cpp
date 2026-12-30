#include "Socket.hpp"

#include <cerrno>
#include <fcntl.h>
#include <sys/socket.h>
#include <type_traits>
#include <utility>

static_assert(!std::is_copy_constructible_v<Socket>);
static_assert(!std::is_copy_assignable_v<Socket>);

bool isClosed(int fd) {
    return ::fcntl(fd, F_GETFD) == -1 && errno == EBADF;
}

int main() {
    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return 1;

    {
        Socket original(fd);
        Socket moved(std::move(original));
        if (original.get() != -1 || moved.get() != fd) return 2;

        int replaced = ::socket(AF_INET, SOCK_STREAM, 0);
        if (replaced < 0) return 3;
        Socket destination(replaced);
        destination = std::move(moved);
        if (moved.get() != -1 || destination.get() != fd) return 4;
        if (!isClosed(replaced) || isClosed(fd)) return 5;
    }

    return isClosed(fd) ? 0 : 6;
}
