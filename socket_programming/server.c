#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>

#define CLNT_MAX 10
#define MSG_LEN_MAX 1024

int clnt_socks[CLNT_MAX];

void* clnt_connect(void* arg) {
    int clnt_sock = (int)arg;
    int str_len = 0;
    char msg[MSG_LEN_MAX];
    while(1) {
        str_len = read(clnt_sock, msg, sizeof(msg));
        if(str_len == -1) {
            printf("clnt[%d] close\n", clnt_sock);
            break;
        }
        printf("%s\n", msg);
    }

    close(clnt_sock);
    pthread_exit(0);
    return NULL;
}
int main(int argc, char** argv) {
    int serv_sock;
    struct sockaddr_in addr;
    serv_sock = socket(PF_INET, SOCK_STREAM, 0);

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(atoi(argv[1]));

    if(bind(serv_sock, &addr, sizeof(addr)) == -1) {
        printf("bind error\n");
    }

    if(listen(serv_sock, 5) == -1) printf("listen error\n");
     
    struct sockaddr_in clnt_addr;
    int clnt_addr_size, clnt_sock, recv_len;
    char buff[MSG_LEN_MAX];
    while(1) {
        clnt_addr_size = sizeof(clnt_addr);
        clnt_sock = accept(serv_sock, &clnt_addr, &clnt_addr_size);

        while(1) {
            recv_len = recv(clnt_sock, buff, MSG_LEN_MAX, 0);
			if(!recv_len) {
				printf("Connect finish\n");
				break;
			}
			write(1, "recv : ", 7);
			write(1, buff, recv_len);
            memset(buff, 0, recv_len);
        }
    }

    return 0;
}