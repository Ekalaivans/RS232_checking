#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd = open("/dev/ttyS1", O_RDWR);
    if (fd < 0) {
        perror("Cannot open /dev/ttyS1");
        return 1;
    }

    char *msg = "Hello RS232";
    write(fd, msg, strlen(msg));

    char buf[100];
    int n = read(fd, buf, sizeof(buf)-1);
    if (n > 0) {
        buf[n] = '\0';
        printf("Received: %s\n", buf);
    } else {
        printf("No data received. Check loopback wiring!\n");
    }

    close(fd);
    return 0;
}

