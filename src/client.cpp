#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>

int main() {
    const int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        std::perror("socket");
        return 1;
    }

    // 客户端在这里填写对端地址。本地端口由内核选择。
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(18888);
    const int result = inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    if (result != 1) {
        if (result == 0) {
            std::fprintf(stderr, "Invalid IPv4 address\n");
        } else {
            std::perror("inet_pton");
        }
        close(fd);
        return 1;
    }

    // connect 成功后直接使用原来的 fd 通信。
    const int ret = connect(fd, reinterpret_cast<const sockaddr*>(&server_addr),
                            sizeof(server_addr));
    if (ret == -1) {
        std::perror("connect");
        close(fd);
        return 1;
    }
    std::printf("connected fd=%d\n", fd);
    std::fflush(stdout);
    std::getchar();
    close(fd);
    return 0;
}
