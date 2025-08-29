#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <qp0ztrc.h>

#define READPID_DEBUG 0x000001

pid_t readpid(const char* pidfile, int flags) {
{
    int debug = flags & READPID_DEBUG;

    int fd = open(pidfile, O_RDONLY);
    if(fd == -1)
    {
        if (debug) {
            Qp0zLprintf("open failed: %d\n", errno);
        }
        return (pid_t) -1;
    }

    char buffer[20];
    int nread = read(fd, buffer, sizeof(buffer));
    close(fd);

    if (nread > 11) {
        // Max pid file is 10 digits plus a newline
        // if we read more than that, it's invalid

        if (debug) {
            Qp0zLprintf("pid file contains invalid data\n");
        }

        return (pid_t) -1;
    }
    buffer[nread] = 0;


    // Simple conversion from ASCII numerals to EBCDIC numerals
    for (int i = 0; i < nread; i++) {
        buffer[i] += 0xC0;
    }

    unsigned long pid = 0;
    sscanf(buffer, "%lu", &pid);

    if (sscanf(buffer, "%lu", &pid) != 1 || pid == 0) {
        if (debug) {
            Qp0zLprintf("sscanf failed\n");
        }
        return (pid_t) -1;
    }

    return (pid_t) pid;
}


}
