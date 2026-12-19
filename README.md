# Chat Workshop · 从一条 TCP 连接到多人聊天室

这是科大 VLab 上的独立练习仓库，路径为 `/home/ubuntu/chat-workshop`。使用 Linux、C++17 和原生 Socket。从空目录逐步开发，保留每个阶段可验证的版本。已有的 `/home/ubuntu/chat` 单独维护。

## 从这里接着学

- 第 2 课的 [C++ 客户端](src/client.cpp) 已能接入 [服务端](src/server.cpp)，目前只验证建立和关闭连接。接下来由开发 B 提交分支并在 GitHub 创建合并请求，验收后再开始字节回显。
- 复用教学方法见 [新项目启动模板](docs/TEACHING-TEMPLATE.md)。
- 每次换对话，先读 [项目指令](AGENTS.md)、[学习路线](docs/ROADMAP.md) 和 [最近的 AI 日志](docs/AI-LOG.md)，再检查实际所在分支和未提交的练习。

## 第 2 课 · 用 C++ 客户端联调

在两个 VLab 终端中进入本项目根目录。确认 18888 端口没有其他监听程序。第一个终端执行

```sh
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -g src/server.cpp -o build/server
g++ -std=c++17 -Wall -Wextra -Wpedantic -g src/client.cpp -o build/client
./build/server
```

第二个终端执行 `./build/client`。服务器输出 conn_fd 和 client_port，客户端立即输出 connected fd。两个进程各自管理 fd，编号可以重复。可在第三个终端执行 `ss -tn 'sport = :18888 or dport = :18888'` 核对双方端口。

先在客户端按回车，再在服务端按回车。此时再次启动客户端，预期提示连接被拒绝。紧接着运行 `echo $?` 应看到退出码 1。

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
