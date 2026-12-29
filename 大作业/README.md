# GridLab  ·  15 网格机器人强化学习系统

先完整解压，在含 main.cpp 的目录中运行，保留 maps 与 results。使用 C++17 标准库，无第三方依赖。实测 Debian / g++ 14.2.0。中文控制台请使用 UTF-8。

## 启动

Windows 已安装 MinGW-w64 且 g++ 在 PATH 时双击 run.bat。Visual Studio 2022 可从 Developer Command Prompt 进入项目目录运行 run.bat，或新建空控制台工程，仅添加 main.cpp 和三个 hpp，设置 C++17、/utf-8，工作目录指向本目录。Windows 脚本未在 Windows 实机测试。

Linux / macOS 在项目目录执行

    g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o grid
    ./grid

可选 CMake 3.15+ 方式为 cmake -S . -B build 然后 cmake --build build。多配置生成器的可执行文件可能在 Debug 或 Release 下。请始终从项目根目录启动。三个 cpp 各有一个 main，不可同时链接到一个程序。

## 现场演示（约 3 分钟）

1. 选 1 查看地图。选 6 先验证 BFS 为 22 步。选 5，输入 30 和 n，观察贪心路线在 3 步后陷入循环。选 7 再输入 1 3，解释训练时探索与正式评估的区别。
2. 选 9 输入 demo，选 0 退出。重新运行，选 10 输入 demo、y，确认显示已训练 30 回合。选 5，输入 70、n。此时贪心评估成功且为 22 步。选 8 输入 1 1 查看四个方向的 Q 值。选 11 输入 session 导出记录。
3. 选 12 输入 100，查看 9 组结果。选 2 输入 maps/blocked.txt 和 y，选 6 说明不可达。切换 maps/maze.txt 后再训练 500 回合。修改地图或参数需要确认，会清空旧模型，请先保存。
4. 在没有 demo.sav 的新目录也可用 ./grid < demo.in 执行同一进程内的恢复演示。若已有 demo.sav，先改用空目录，避免覆盖询问影响输入顺序。

## 测试与复现

    g++ -std=c++17 -O2 tests.cpp -o check
    ./check
    g++ -std=c++17 -O2 reproduce.cpp -o reproduce
    ./reproduce
    ./grid --bench maps/campus.txt 100

check 临时写入并删除 gridlab_test_temp.sav，请保留该文件名用于测试。reproduce 在已有的 results 目录重新生成两张图的 540 次训练、默认种子历史、Q 表和快照。菜单 12 和 --bench 覆盖当前目录的 compare_runs.csv、compare_summary.csv。菜单 11 同名 CSV 也会覆盖。Linux 下 sh verify.sh 可在临时新目录自动完成编译、回归、菜单和批量实验。结果文件中的 .sav 如需用菜单打开，请先复制到工作目录，例如将 results/campus.sav 复制为 campus.sav，选 10 输入 campus 和 y。

## 数据约定

- maps/*.txt 每个非空白字段为一行，行宽相等，至多 40×40。S 起点、G 终点各一个，# 障碍，. 通路。坐标从 1 开始，先行后列。编辑时可把 S 或 G 移至普通格子，原位置变为通路。campus 为多路径，maze 为长走廊，blocked 为不可达，one 为一步到达，invalid 用于拒绝测试。
- 设置依次为学习率 (0,1]、折扣与探索率 [0,1]、步奖/碰撞奖/终点奖各 [-1000,1000]、步限 [1,5000]、非负 int 种子。回合总数最多十万。对比实验每次训练最多五千回合且回合数乘步限不超过两百万。菜单 12 保留当前地图、奖励、折扣和步限，替换学习率、探索率和种子，不改当前模型。
- GRIDLAB1 快照顺序为标识和行数、地图、八个设置、按行展开的各状态四个 Q 值、历史条数、各回合步数/成功标记/碰撞数/累计奖励、mt19937 状态、END。快照用于程序内恢复，跨标准库建议重训。
- history 的 episode 从 1 开始，steps 含碰撞，success 为 0 或 1，hits 为碰撞次数，reward 为累计即时奖励。q 的 row,col 为行列，up,right,down,left 为动作值，墙格和终点初始值为零且不更新。
- runs 每行依次为学习率、探索率、种子、训练回合数、训练成功次数、评估是否成功、评估步数、最短距离、超出最短路的步数、停止原因。cycle 是重复状态，timeout 是步限耗尽，ok 是到达。summary 按参数统计种子数、成功数、百分比、成功平均步数与 BFS。NA 表示无适用数值，BFS 为 -1 表示不可达。
