# AI 协作日志

按教学步骤追加。角色用于演练分工，实际操作人单独标明。提交哈希以 Git 历史为准。

## 2026-12-17 · 第 0 阶段 · main · Leader

**目标与分工**　用户提出从零开发、三角色协作、逐步升级与保留练习。AI 负责只读检查环境、新建独立仓库、编写教学资料和提交。没有多人独立开发或评审。

**环境检查**　通过 `ssh vlab` 进入 VLab。用 `pwd`、`ls -ld`、`git rev-parse --show-toplevel` 和路径存在性检查确认位置。检查上级目录的 AGENTS.md、Git 版本与提交身份，使用 `git -C chat log -2` 和 `git -C chat config --local --get` 只读核对已有项目。Git 2.43.0，当前环境没有默认提交身份。用 `command -v g++ make cmake` 找到 g++ 和 Make，当前 PATH 未找到 CMake。没有安装依赖。

**创建与文件**　执行 `cd /home/ubuntu`、`mkdir chat-workshop`、`cd chat-workshop`、`git init -b main`、`mkdir docs`。`git status --short --branch` 显示空 main，`git remote -v` 无输出。通过 SSH 以禁止覆盖的方式新建以下四份文档。

| 文件 | AI 所做工作 |
| --- | --- |
| README.md | 项目范围、下一课与最终三人验收场景 |
| AGENTS.md | 教学节奏、留空与补全、Git 交接、测试和记录约定 |
| docs/ROADMAP.md | 分阶段任务、分支演练、协议选型与并发模型比较 |
| docs/AI-LOG.md | 建立日志并记录本次操作 |

**本步检查与提交命令**　用 `test -s`、`wc -l` 和 `grep` 核对文件及章节。`git add -- README.md AGENTS.md docs/ROADMAP.md docs/AI-LOG.md` 后用 `git diff --cached --stat`、`git diff --cached --check` 和 `git diff --cached --name-only` 检查。用 `git -c user.name=Codex -c user.email=codex@local.invalid commit -m "docs: 初始化聊天室教学路线、协作约定和 AI 日志"` 临时指定 AI 署名，不改全局或仓库身份。提交后用 `git log -1`、`git ls-tree -r --name-only HEAD` 和 `git status -sb` 核验。提交结果随 Git 历史追踪，下一次记录短哈希。

**范围与交接**　本阶段只准备文档，没有程序可编译或联调。下一步由开发 A 在 `feat/server-listen` 中解释并实现监听端，第一个练习区分监听 fd 和已连接 fd。当前尚未创建功能分支。

## 2026-12-18 · 教学方法 · docs/teaching-template · Leader

- 上次初始化提交 8e2eea9 已核实，main 干净。用户提出跨项目复用和现成库知识补充。AI 新建 docs/TEACHING-TEMPLATE.md，追加本日志。没有修改旧项目或全局指令。
- 经 ssh vlab 用 pwd、git status -sb、git branch -avv、git log、git diff、cat 核对进度。用 head、sed、grep 只读核对旧项目 protocol.hpp、protocol.cpp 和 Makefile。确认使用 nlohmann/json，长度头由项目处理。查阅 nlohmann/json、RFC 6455 和 RFC 6121。
- 执行 git switch -c docs/teaching-template。文档验收用 grep、git diff --cached --check。提交命令为 git add -- docs/TEACHING-TEMPLATE.md docs/AI-LOG.md 和 git -c user.name=Codex -c user.email=codex@local.invalid commit，后续同样使用一次性 AI 署名。下步审查并合并模板，然后进入第一课。

## 2026-12-18 · 第 1 课监听部分 · feat/server-listen · 开发 A

- 上一分支文档提交 551955b 通过差异检查。执行 git switch main、git merge --no-ff docs/teaching-template，合并提交 b8fa6ac。grep 复核模板三个章节，git log --graph 和 git status -sb 确认 main 干净。执行 git switch -c feat/server-listen。
- 用户要求开始第一课。AI 新增 src/server.cpp，调用 socket、bind、listen，只监听 127.0.0.1:18888。暂用 getchar 让内核队列可观察。新增 .gitignore 忽略 /build/，更新 README.md 复现步骤和本日志。参考 Linux listen(2)、accept(2) 手册。
- 先用 ss -H -ltn 'sport = :18888' 确认没有旧监听。执行 mkdir src build，g++ -std=c++17 -Wall -Wextra -Wpedantic -g src/server.cpp -o build/server，编译无警告。用 LC_ALL=C timeout 10s python3 - 运行临时探针，子进程启动服务端，socket.create_connection 建立回环连接，ss 观察队列，发送回车并等待退出。未安装依赖。
- 实测 listen_fd=3，监听行 Recv-Q 从 0 变 1，Send-Q 为 8。第二进程绑定同一地址报 Address already in use 并返回 1。首进程回车退出后监听消失。尚未实现 accept 或收发。
- 用 git add -- .gitignore src/server.cpp README.md docs/AI-LOG.md、git diff --cached、git diff --cached --check 审查并以临时署名提交。留给用户的练习是取出一条连接、打印并关闭新 fd，处理失败。下次先读用户修改，再测试和评审，暂不合入 main。

## 2026-12-18 · 第 1 课接入与关闭 · feat/server-listen · 开发 A / Leader

- 核对上次提交 8cdc168。用户已在 src/server.cpp 完成 client_addr、len、accept、错误清理、打印和关闭。用户另改的 docs/TEACHING-TEMPLATE.md 保持未暂存，不并入服务端提交。
- AI 先编译测试用户版本。接入与失败路径均正确，标准输出接管道时直到 getchar 结束才看到 conn_fd。保留接入逻辑，统一格式和 std::perror，增加 ntohs 显示客户端端口和 fflush 刷新。同步 README.md 的两客户端实验和本日志。
- 用 g++ -std=c++17 -Wall -Wextra -Wpedantic -g src/server.cpp -o build/server 编译。以 LC_ALL=C timeout 12s python3 - 临时启动程序和两条回环连接，通过 ss -H -ltn 'sport = :18888'、/proc/<pid>/fd 与管道读取核对。首个客户端使用端口 41164，服务端在回车前打印匹配的端口和 conn_fd=4，listen_fd=3 保持有效。第二个连接入队，Recv-Q 从 0 变 1，进程仍有两个 Socket。
- 验证端口占用返回 1。只在另一个测试子进程限制 RLIMIT_NOFILE 为 4，触发 accept 的 Too many open files，返回 1 并释放监听端。正常退出后无监听，新连接被拒绝。未改变系统配置。
- 审查及集成步骤为 git add -- src/server.cpp README.md docs/AI-LOG.md、git diff --cached --check、git diff --cached、git commit、git diff main...HEAD、git switch main、git merge --no-ff feat/server-listen，使用临时 Codex 署名。下次核对合并与复测结果，准备开发 B 客户端练习。

## 2026-12-19 · 第 2 课客户端起步 · feat/client-connect · 开发 B

- 上一课服务端接入提交 dcd266c 合入 main 得到 7b7e180，合并后复测接入、队列、错误处理和退出均通过。本课 Git 和 GitHub 操作由用户完成。AI 只读核对分支文件，当前分支和 main 均指向 23915f7，尚无远端。
- 用户已建客户端分支。AI 新增 src/client.cpp，在 socket 后用 htons 和 inet_pton 准备目标地址，留下 connect 与收尾练习。追加本日志。用 ss -H -ltn 检查到 18888 已有监听，未连接或停止该程序。
- 运行 mkdir -p build、g++ -std=c++17 -Wall -Wextra -Wpedantic -g src/client.cpp -o build/client 和 ./build/client。编译无警告，按预期打印 TODO 并返回 2。此结果只验证骨架，没有进行网络联调。
- 下次先检查用户补写的 connect，验证连接成功、无监听时失败和资源清理，再指导用户提交、推送分支、通过 GitHub PR 合并和同步。

## 2026-12-19 · 第 2 课客户端接入 · feat/client-connect · 开发 B

- 用户在 src/client.cpp 完成 connect、错误处理、等待回车和关闭 fd。AI 先运行用户版本，确认管道中成功提示直到输入回车才出现。保留连接逻辑，为输出增加换行和 std::fflush(stdout)，统一格式。更新 README.md 和本日志。
- 分别使用 g++ -std=c++17 -Wall -Wextra -Wpedantic -g 编译 src/server.cpp 和 src/client.cpp 到 build/。两次使用 LC_ALL=C timeout 12s python3 - 启动两个实际进程，配合 ss 和 /proc/<pid>/fd 观察。修正后测试中服务端 listen_fd=3、conn_fd=4，客户端 fd=3，客户端本地端口 47274 与服务端记录一致。回车前已读到客户端提示，两端正常退出码均为 0。服务端启动前和停止后均验证连接被拒绝、客户端退出码 1。
- 本次未执行 Git 操作。用户反馈 GitHub SSH 公钥认证失败。只检查了 SSH 公钥文件名、拟用路径和配置文件是否存在。后续由用户完成身份配置、提交、推送和 PR。
