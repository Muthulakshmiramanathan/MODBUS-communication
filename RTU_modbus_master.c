#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

// HEX print function
void print_hex(const char *label, unsigned char *buf, int len) {
    printf("%s: ", label);
    for (int i = 0; i < len; i++) {
        printf("%02X ", buf[i]);
    }
    printf("\n");
}

int main() {
    int fd = open("/dev/pts/1", O_RDWR);  // MASTER uses pts/1

    unsigned char req[8];
    unsigned char resp[8];

    int counter = 0;

    while (1) {
        // 🔹 Build READ frame (register 51)
        req[0] = 0x01; // Slave ID
        req[1] = 0x03; // Function (Read)
        req[2] = 0x00;
        req[3] = 0x33; // Address 51
        req[4] = 0x00;
        req[5] = 0x01;

        req[6] = 0x00; // dummy CRC
        req[7] = 0x00;

        // Send
        print_hex("TX", req, 8);
        write(fd, req, 8);

        // Receive
        int n = read(fd, resp, 7);

        if (n > 0) {
            print_hex("RX", resp, n);

            int value = (resp[3] << 8) | resp[4];
            printf("Status = %d\n", value);

            if (value == 7) {
                printf("Device READY\n");
                break;
            }
        }

        sleep(1);
    }

    // 🔹 TURN ON command
    req[0] = 0x01;
    req[1] = 0x06;
    req[2] = 0x00;
    req[3] = 0x00;
    req[4] = 0x00;
    req[5] = 0x01;

    req[6] = 0x00;
    req[7] = 0x00;

    print_hex("TX", req, 8);
    write(fd, req, 8);

    printf("TURN ON command sent\n");

    return 0;
}