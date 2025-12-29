#include "net_utils.h"
#include <fcntl.h>
#include <unistd.h>

int makeNonBlocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1)
        return -1;
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) /// set current fd flag to non-blocking
        return -1;
    return 0;
}