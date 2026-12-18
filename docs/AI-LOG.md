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
