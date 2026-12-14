#include <epoll_threads_server.h>

int epoll_initializer(int sockfd)
{
    int epfd;
    if((epfd = epoll_create(_EPOLL_SIZE_)) == -1){
        perror("epoll_initializer , epoll_create failed");
        return -1;
    }
    struct epoll_event node;
    node.data.fd = sockfd;
    node.events = EPOLLIN | EPOLLET; // 边缘模式监听读事件
    if((epoll_ctl(epfd, EPOLL_CTL_ADD, sockfd, &node)) == -1){
        perror("epoll_initializer, epoll_ctl failed");
        return -1;
    }
    printf("server start , step [*] , epoll_initializer success, epfd %d\n",epfd);
    return 0;
}
