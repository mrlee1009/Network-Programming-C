#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <pthread.h>

#define CLNT_MAX 10

int clnt_socks[CLNT_MAX];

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
    char buff[200];
    while(1) {
        clnt_addr_size = sizeof(clnt_addr);
        clnt_sock = accept(serv_sock, &clnt_addr, &clnt_addr_size);
        while(1) {
            recv_len = read(clnt_sock, buff, 200);
            printf("recv : ");
            for(int i=0; i<recv_len; i++) printf("%02X", (unsigned char))
        }
    }

    return 0;
}