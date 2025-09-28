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