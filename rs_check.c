#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <string.h>

int main() {
    int fd;
    struct termios tty;

    // Open COM2 (ttyS1)
    fd = open("/dev/ttyS1", O_RDWR | O_NOCTTY);
    if (fd < 0) {
        perror("Error opening /dev/ttyS1");
        return 1;
    }

    // Configure serial port
    tcgetattr(fd, &tty);
    cfsetospeed(&tty, B9600);
    cfsetispeed(&tty, B9600);
    tty.c_cflag &= ~PARENB; // No parity
    tty.c_cflag &= ~CSTOPB; // 1 stop bit
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;     // 8 data bits
    tty.c_cflag |= CREAD | CLOCAL;
    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    tty.c_oflag &= ~OPOST;
    tcsetattr(fd, TCSANOW, &tty);

    // Message to send
    char *msg = "Hello RS232";
    write(fd, msg, strlen(msg));

    // Buffer to read response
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

