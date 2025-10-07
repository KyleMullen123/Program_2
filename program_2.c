#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1"  
#define SERVER_PORT 5000        
#define BUFFER_SIZE 1024


int connect_to_registry() {
    int sock;
    struct sockaddr_in server_addr;

    
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        exit(EXIT_FAILURE);
    }

    
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    return sock;  
}


void send_request(int sock, const char *request) {
    send(sock, request, strlen(request), 0);
}


void receive_response(int sock) {
    char buffer[BUFFER_SIZE];
    int bytes = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (bytes > 0) {
        buffer[bytes] = '\0';
        printf("Registry Response: %s\n", buffer);
    } else {
        printf("No response or connection closed.\n");
    }
}

int main() {
    int sock = connect_to_registry(); 
    char command[BUFFER_SIZE];
    char filename[BUFFER_SIZE];
    char request[BUFFER_SIZE];

    printf("Enter a command: \n");

    
    while (1) {
        printf("> ");  
        fflush(stdout);

        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;  
        }

        
        command[strcspn(command, "\n")] = '\0';

       
        if (strcasecmp(command, "JOIN") == 0) {
            snprintf(request, sizeof(request), "JOIN\n");
            send_request(sock, request);
            receive_response(sock);

       
        } else if (strcasecmp(command, "PUBLISH") == 0) {
            printf("Enter filename to publish: ");
            if (fgets(filename, sizeof(filename), stdin) == NULL) continue;
            filename[strcspn(filename, "\n")] = '\0';

            snprintf(request, sizeof(request), "PUBLISH %s\n", filename);
            send_request(sock, request);
            receive_response(sock);

       
        } else if (strcasecmp(command, "SEARCH") == 0) {
            printf("Enter a file name: ");
            if (fgets(filename, sizeof(filename), stdin) == NULL) continue;
            filename[strcspn(filename, "\n")] = '\0';

            snprintf(request, sizeof(request), "SEARCH %s\n", filename);
            send_request(sock, request);
            receive_response(sock);

      
        } else if (strcasecmp(command, "EXIT") == 0) {
            printf("Exit\n");
            close(sock);
            break;

       
        } else {
            printf("Unknown command. Use JOIN, PUBLISH, SEARCH, EXIT.\n");
        }
    }

    return 0;
}