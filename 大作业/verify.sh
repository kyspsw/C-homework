#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cp -r maps *.cpp *.hpp demo.in "$work/"
cd "$work"
mkdir results
for i in main tests reproduce; do
  g++ -std=c++17 -O2 -Wall -Wextra -pedantic "$i.cpp" -o "$i"
done
./tests
./main < demo.in > log
grep -q '已恢复' log
test "$(grep -c '贪心评估  成功  22 步' log)" = 2
test "$(wc -l <session_history.csv)" = 101
printf 'bad\n7\n2\nmaps/invalid.txt\n3\n1 1 S\n8\n99 0\n10\nmissing\n0\n' | ./main > errors
for msg in 请输入 暂无记录 矩形 重复修改 坐标越界 快照不存在; do grep -q "$msg" errors; done
./reproduce > /dev/null
echo 'Independent build, tests, menu, restore and benchmarks passed.'
