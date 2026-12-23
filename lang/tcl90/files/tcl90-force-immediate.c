#define _GNU_SOURCE
#include <sys/types.h>
#include <sys/socket.h>
#include <dlfcn.h>
#include <errno.h>
#include <poll.h>

int
connect(int fd, const struct sockaddr *addr, socklen_t len)
{
    static int (*real_connect)(int, const struct sockaddr *, socklen_t);
    struct pollfd pfd;
    int rc, error;
    socklen_t error_len;

    if (!real_connect) real_connect = dlsym(RTLD_NEXT, "connect");
    rc = real_connect(fd, addr, len);
    if (rc != -1 || errno != EINPROGRESS ||
        (addr->sa_family != AF_INET && addr->sa_family != AF_INET6)) return rc;
    pfd.fd = fd; pfd.events = POLLOUT; pfd.revents = 0;
    if (poll(&pfd, 1, 1000) <= 0) { errno = EINPROGRESS; return -1; }
    error = 0; error_len = sizeof(error);
    if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &error_len) < 0) return -1;
    if (error) { errno = error; return -1; }
    return 0;
}
