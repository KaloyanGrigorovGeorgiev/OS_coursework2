#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#define BUF 512

int main(int argc, char *argv[]) {
    char buf[BUF];
    int fd = open(argv[1], O_RDWR);
    if (fd < 0) { perror("reverse"); return 1; }

    int size = lseek(fd, 0, SEEK_END);

    for (int i = 0; i < size / 2; i++) {
        int j = size - 1 - i;

        lseek(fd, i, SEEK_SET);
        read(fd, buf, 1);
        char left = buf[0];

        lseek(fd, j, SEEK_SET);
        read(fd, buf, 1);
        char right = buf[0];

        lseek(fd, i, SEEK_SET);
        buf[0] = right;
        write(fd, buf, 1);

        lseek(fd, j, SEEK_SET);
        buf[0] = left;
        write(fd, buf, 1);
    }

    close(fd);
    return 0;
}