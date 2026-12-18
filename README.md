# Chat Workshop · 从一条 TCP 连接到多人聊天室

这是科大 VLab 上的独立练习仓库，路径为 `/home/ubuntu/chat-workshop`。使用 Linux、C++17 和原生 Socket。从空目录逐步开发，保留每个阶段可验证的版本。已有的 `/home/ubuntu/chat` 单独维护。

## 从这里接着学

- 第 1 课，开发 A 已实现监听，练习留在 [src/server.cpp](src/server.cpp) 的“练习 1”。先观察等待队列，再用 accept 取出一条连接，成功打印连接 fd，关闭它并保留监听端退出时的清理。失败时打印原因、释放资源并返回非零值。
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

保持连接，在第三个终端重复 ss 命令。未做练习时，监听行的 Recv-Q 应从 0 变为 1，表示内核里有一条已建立、尚待程序取走的连接。完成练习并在取出连接后保留 getchar 暂停时，同样场景应看到队列回到 0，服务端打印两个不同的 fd。依次在客户端和服务端按回车结束，检查监听行消失。

## 最终验收场景

Alice、Bob、Carol 依次登录。Alice 群发，三人各收到一次。Alice 私聊 Bob，只有 Bob 收到私聊正文，Alice 得到发送状态，Carol 看不到正文。Bob 异常退出，其他人收到一次离开通知。Carol 一直不敲键盘也能看到消息。

先让命令行版本完整通过上述场景，再评估扩展。最终保留独立可用的原生网络实现、可复现的测试和有依据的并发模型对比。GUI 是后续独立客户端。
