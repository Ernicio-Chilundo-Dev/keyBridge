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

}