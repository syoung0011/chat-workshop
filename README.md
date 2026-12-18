# Chat Workshop · 从一条 TCP 连接到多人聊天室

这是科大 VLab 上的独立练习仓库，路径为 `/home/ubuntu/chat-workshop`。使用 Linux、C++17 和原生 Socket。从空目录逐步开发，保留每个阶段可验证的版本。已有的 `/home/ubuntu/chat` 单独维护。

## 从这里接着学

- 第 1 课已实现阻塞式监听和单次 accept。入口为 [src/server.cpp](src/server.cpp)。下一步由开发 B 在 feat/client-connect 编写原生 C++ 客户端，替换临时 Python 探针。当前程序尚未收发聊天消息。
- 复用教学方法见 [新项目启动模板](docs/TEACHING-TEMPLATE.md)。
- 每次换对话，先读 [项目指令](AGENTS.md)、[学习路线](docs/ROADMAP.md) 和 [最近的 AI 日志](docs/AI-LOG.md)，再检查实际所在分支和未提交的练习。

## 第 1 课实验

在 VLab 的第一个终端启动程序。看见 listen_fd 后先不按回车。

```sh
cd /home/ubuntu/chat-workshop
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -g src/server.cpp -o build/server
./build/server
```

在同一台 VLab 的第二个终端观察端口并临时创建一个客户端。这里的 Python 只用来测试。

```sh
ss -ltn 'sport = :18888'
python3 -c 'import socket; c = socket.create_connection(("127.0.0.1", 18888), timeout=3); print(c.getsockname()); input("保持连接，按回车退出")'
```

保持第一个客户端连接，在第三个终端重复 ss 命令。观察服务端已打印的 conn_fd 和 client_port。后者应与 Python 输出中的本地端口相同。再用另一终端执行相同的 Python 命令，重复观察监听行。

| 时刻 | 监听行 Recv-Q | 服务端行为 |
| --- | --- | --- |
| 客户端尚未连接 | 0 | 已打印 listen_fd，等待 accept 返回 |
| 首个客户端连入并打印 conn_fd | 0 | 连接已被取走，服务端停在 getchar |
| 第二个客户端连入 | 1 | 新连接正在排队，服务端还没有为它取得 fd |

两个客户端先按回车退出，再到服务端按回车结束，检查监听行消失。端口和 fd 的实际数字由系统分配，本例固定的只有服务端端口 18888。

## 最终验收场景

Alice、Bob、Carol 依次登录。Alice 群发，三人各收到一次。Alice 私聊 Bob，只有 Bob 收到私聊正文，Alice 得到发送状态，Carol 看不到正文。Bob 异常退出，其他人收到一次离开通知。Carol 一直不敲键盘也能看到消息。

先让命令行版本完整通过上述场景，再评估扩展。最终保留独立可用的原生网络实现、可复现的测试和有依据的并发模型对比。GUI 是后续独立客户端。
