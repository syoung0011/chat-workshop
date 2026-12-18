#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>

int main() {
    // 1. 创建一个 IPv4 TCP 套接字。fd 是本进程操作它的编号。
    const int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        std::perror("socket");
        return 1;
    }

    // 2. 只允许同一台 VLab 主机上的客户端访问。
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(18888);
    if (bind(listen_fd, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) == -1) {
        std::perror("bind");
        close(listen_fd);
        return 1;
    }

    // 3. 让内核为这个端口接收连接，保留等待被取走的连接。
    if (listen(listen_fd, 8) == -1) {
        std::perror("listen");
        close(listen_fd);
        return 1;
    }
    std::printf("listen_fd=%d 127.0.0.1:18888\n", listen_fd);
    std::fflush(stdout);

    // 练习 1：在这里取出一条连接，打印它的 fd，退出前关闭它。
    // 暂时用回车控制退出，便于在另一个终端观察内核的队列。
    std::getchar();
    close(listen_fd);
    return 0;
}
