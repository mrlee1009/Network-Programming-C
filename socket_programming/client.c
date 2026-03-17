#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>

#define MSG_LEN_MAX 1024

int main(int argc, char** argv) {
    int sock = socket(PF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(atoi(argv[1]));

    if(connect(sock, &addr, sizeof(addr)) == -1) printf("connect error\n");

    int dummy = 0;
    char msg[MSG_LEN_MAX];
    int str_len;

    while(1) {
        printf("send : ");
        fgets(msg, MSG_LEN_MAX, stdin);
        if(!strncmp(msg, "exit", 4)) break;

        str_len = send(sock, msg, strlen(msg), 0);
        if(str_len == -1) printf("send error\n");
        
        /* clear the stdin buffer
        int c;
        while ((c = getchar()) != '\n' && c != EOF && c != '\0');
        */

    }

    close(sock);
    return 0;
}