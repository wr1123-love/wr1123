#include <epoll_threads_server.h>

int if_thread_alive(pthread_t tid)
{
    int err;
    //利用信号测试线程是否有效
    err = pthread_kill(tid , 0);
    if(err == ESRCH)
        return 0;
    return 1;
}
