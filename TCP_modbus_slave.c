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
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    unsigned char req[1024], res[1024];

    int counter = 0;
    int status = 0;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1502);

    bind(server_fd, (struct sockaddr*)&server, sizeof(server));
    listen(server_fd, 1);

    printf("Modbus TCP Slave running on port 1502...\n");

    socklen_t len = sizeof(client);
    client_fd = accept(server_fd, (struct sockaddr*)&client, &len);

    printf("Client connected\n");

    while (1) {
        int n = recv(client_fd, req, sizeof(req), 0);
        if (n <= 0) break;

        print_hex("REQ", req, n);

        unsigned char function = req[7];

        // 🔹 READ (Function 03)
        if (function == 0x03) {
            counter++;
            if (counter > 5) status = 7;

            res[0] = req[0]; // Transaction ID
            res[1] = req[1];
            res[2] = 0x00;
            res[3] = 0x00;
            res[4] = 0x00;
            res[5] = 0x05;
            res[6] = req[6]; // Unit ID
            res[7] = 0x03;
            res[8] = 0x02;
            res[9] = 0x00;
            res[10] = status;

            print_hex("RES", res, 11);
            send(client_fd, res, 11, 0);
        }

        // 🔹 WRITE (Function 06)
        if (function == 0x06) {
            printf("TURN ON command received\n");

            // Echo back request (standard Modbus response)
            send(client_fd, req, 12, 0);
        }
    }

    close(client_fd);
    close(server_fd);
    return 0;
}