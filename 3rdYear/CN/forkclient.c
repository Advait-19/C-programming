#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 5000
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];

if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
      printf("Socket creation error\n");
      return -1;
}

serv_addr.sin_family = AF_INET;
serv_addr.sin_port = htons(PORT);


if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
      printf("Invalid address / Address not supported\n");
      return -1;
}
if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
      printf("Connection Failed\n");
      return -1;
}

printf("Connected to chat server.\n");
printf("Type your messages (type 'logout' to disconnect):\n");

while (1) {
     printf("> ");
     fgets(message, BUFFER_SIZE, stdin);
     message[strcspn(message, "\n")] = 0;
        send(sock, message, strlen(message), 0);
        if (strcmp(message, "logout") == 0) {
            printf("Logging out...\n");
            break;
        }
        int valread = read(sock, buffer, BUFFER_SIZE);
        if (valread > 0) {
            buffer[valread] = '\0';
            printf("Server: %s\n", buffer);
        } else {
            printf("Server closed connection.\n");
            break;
        }
}

close(sock);
return 0;
}
