#include <epoll_threads_server.h>

void * response_busines(void * arg)
{
    int csock;
    csock = *(int *)arg;
    char * errstr = "404 Not fond , Please tryagain.\n";
    char buffer[_BUFFER_];
    bzero(buffer,sizeof(buffer));

    int len;
    //如果是循环读取，使用 MSG_DONTWAIT 非阻塞 recv
    if((len = recv(csock,buffer,sizeof(buffer),0)) == -1){
        perror("response_busines recv failed");
        return NULL;
    }

    if(len > 0)
        send(csock,errstr,strlen(errstr),MSG_NOSIGNAL);
    else{
        //==0 客户端断开，取消监听
        epoll_ctl(epfd,EPOLL_CTL_DEL,csock,NULL);
        close(csock);
        printf("client exit , ctl_del and close sock\n");
    }
    return NULL;
}
