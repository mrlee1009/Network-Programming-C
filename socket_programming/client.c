#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>

#define MSG_LEN_MAX 1024

void* rcv(void* arg) {
    int sock = (int)arg;
    char buff[MSG_LEN_MAX];
    int str_len;

    while(1) {
        str_len = read(sock, buff, sizeof(buff));
        if(str_len == -1) {
            printf("sock close\n");
            break;
        }
        printf("%s", buff);
    }

    pthread_exit(0);
    return 0;
}

int main(int argc, char** argv) {
    int sock = socket(PF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr;
    pthread_t r_thread;

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(atoi(argv[1]));

    if(connect(sock, &addr, sizeof(addr)) == -1) printf("connect error\n");

    char msg[MSG_LEN_MAX], tmp[MSG_LEN_MAX - 30];   
    char name[30];
    int str_len;

    printf("write your nickname : ");
    fgets(name, sizeof(name), stdin);
    name[strlen(name)-1] = '\0';

    pthread_create(&r_thread, NULL, rcv, (void*)sock);
    while(1) {
        printf("send : ");
        fgets(tmp, MSG_LEN_MAX, stdin);
        if(!strncmp(tmp, "exit", 4)) break;

        sprintf(msg, "[%s] : %s", name, tmp);
        str_len = send(sock, msg, strlen(msg), 0);
        if(str_len == -1) printf("send error\n");
        memset(msg, 0, strlen(msg));
    }

    close(sock);
    return 0;
}