#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

void write_hex(unsigned char b) {
    const char h[] = "0123456789ABCDEF";
    char out[2];
    out[0] = h[b >> 4];
    out[1] = h[b & 0xF];
    write(1, out, 2);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        write(2, "Usage: hexdump <filename>\n", 25);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("hexdump");
        return 1;
    }

    unsigned char buf[16];
    int n, i;

    while ((n = read(fd, buf, 16)) > 0) {
        for (i = 0; i < 16; i++) {
            if (i < n) {write_hex(buf[i]);}
            else write(1, "  ", 2);

            if (i == 7) write(1, "  ", 2);
            else if (i < 15)  write(1, " ", 1);
        }

        write(1, "   ", 3);

        for (i = 0; i < 16; i++) {
            if (i < n && buf[i] >= 32 && buf[i] <= 127)
                write(1, &buf[i], 1);
            else
                write(1, ".", 1);
        }

        write(1, "\n", 1);
    }

    close(fd);
    return 0;
}