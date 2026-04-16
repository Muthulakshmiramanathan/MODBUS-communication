#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

// HEX print
void print_hex(const char *label, unsigned char *buf, int len) {
    printf("%s: ", label);
    for (int i = 0; i < len; i++) {
        printf("%02X ", buf[i]);
    }
    printf("\n");
}

int main() {
    int fd = open("/dev/pts/2", O_RDWR);  // SLAVE uses pts/2

    unsigned char req[8];
    unsigned char res[7];

    int counter = 0;

    while (1) {
        int n = read(fd, req, 8);

        if (n > 0) {
            print_hex("REQ", req, n);

            // READ request
            if (req[1] == 0x03) {
                counter++;

                int status = (counter > 5) ? 7 : 0;

                res[0] = req[0];
                res[1] = 0x03;
                res[2] = 0x02;
                res[3] = 0x00;
                res[4] = status;

                res[5] = 0x00;
                res[6] = 0x00;

                print_hex("RES", res, 7);
                write(fd, res, 7);
            }

            // WRITE request
            if (req[1] == 0x06) {
                printf("TURN ON received\n");
            }
        }
    }
}