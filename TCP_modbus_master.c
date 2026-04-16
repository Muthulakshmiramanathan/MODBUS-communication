#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

// HEX print
void print_hex(const char *label, unsigned char *buf, int len) {
    printf("%s: ", label);
    for (int i = 0; i < len; i++) {
        printf("%02X ", buf[i]);
    }
    printf("\n");
}

int main() {
    int sock;
    struct sockaddr_in server;
    unsigned char response[1024];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    // 👉 CHANGE THIS IP to your PC IP
    server.sin_addr.s_addr = inet_addr("192.168.1.103");
    server.sin_family = AF_INET;
    server.sin_port = htons(1502);

    // Connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Connection failed\n");
        return 1;
    }

    printf("Connected to Modbus TCP Slave\n");

    // 🔁 READ LOOP
    while (1) {
        unsigned char req[] = {
            0x00,0x01,  // Transaction ID
            0x00,0x00,  // Protocol ID
            0x00,0x06,  // Length
            0x01,       // Unit ID
            0x03,       // Function (Read)
            0x00,0x33,  // Register 51
            0x00,0x01   // Read 1 register
        };

        print_hex("TX", req, 12);
        send(sock, req, 12, 0);

        int len = recv(sock, response, sizeof(response), 0);

        if (len > 0) {
            print_hex("RX", response, len);

            int value = (response[9] << 8) | response[10];
            printf("Status = %d\n", value);

            if (value == 7) {
                printf("Device READY\n");
                break;
            }
        }

        sleep(1);
    }

    // 🔹 WRITE TURN ON
    unsigned char req2[] = {
        0x00,0x02,
        0x00,0x00,
        0x00,0x06,
        0x01,
        0x06,
        0x00,0x00,
        0x00,0x01
    };

    print_hex("TX", req2, 12);
    send(sock, req2, 12, 0);

    printf("TURN ON command sent\n");

    close(sock);
    return 0;
}