#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 500
#define SERVER_IP "190.168.1.10"

// Function to capture a key without enter
char getch(){
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    TCSETATTR(STDIN_FILENO, TCSANOW, &newt);
    return ch;
}

int main(void)
{
    int sock;
    struct sockaddr_in server_addr;
    char key;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Faild to create socket!");
        exit(1);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Connect to the Android server
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0)
    {
        perror("Invalid address!");
        exit(1);
    }

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Faild to connect!");
        exit(1);
    }

    printf("KeyBridge connect to Android (%s, %d)", SERVER_IP, PORT);
    printf("Press key (ESC to exit!)\n");

    while (1)
    {
        key = getch(); // Capture the key
        if (key == 27) break; // ESC to exit

        send(sock, &key, 1, 0); // Send key
        printf("[Sent] %c\n", key);
    }
    
    close(sock);
    printf("Connection closed.\n");

}