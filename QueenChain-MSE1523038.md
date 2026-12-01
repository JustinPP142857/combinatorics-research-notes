# 7×7 皇后变步长覆盖问题

在空白 7×7 棋盘上，皇后走遍 49 格最少需要 **20 次移动**。把起始格也编一个号，答案是 **21 个编号点**。

## 规则与来源

皇后可以从任意一格开始。每次沿水平、竖直或 45° 对角线走正整数格。第一步长度任选，以后每一步与上一步的长度恰差 1。起点、每一步的终点和中途经过的所有方格都计入覆盖；任何方格只能访问一次。连续两步可以同向。两条对角线可以在格心之间相交，原帖图中第 3–4 段与第 5–6 段就在两个格心之间相交。把链接 1→2 算作第一次实际移动，原帖的 10 个编号点构成 9 次移动，长度分别是 6、5、4、3、4、3、4、5、6，恰好覆盖 41 格。[Ed Pegg 的 2015-11-10 原帖](https://math.stackexchange.com/questions/1523038/queen-moves-the-squared-chain-puzzle) · [原图](https://i.sstatic.net/mPAqr.gif)

Karl Scherer 的 Wolfram 演示于 2015-10-26 发布，有独立的对角线开关。他给出的普通 7×7 手工解全走横竖，显示 28 个编号点，源码保存的是 1 个起点和 27 段实际移动。项目说明邀请读者寻找更短解。原帖、演示说明和已核查的公开检索结果中未见上述 20 次最优结论。全球首创性仍待确认。[演示](https://resources.wolframcloud.com/DemonstrationRepository/web/SquaredChainPuzzle/) · [作者说明](https://www.wolframcloud.com/obj/resourcesystem/published/DemonstrationRepository/deployments/SquaredChainPuzzle/SquaredChainPuzzle_Details.nb) · [项目记录和源码入口](https://www.wolframcloud.com/obj/resourcesystem/published/DemonstrationRepository/json/demonstrations/SquaredChainPuzzle/shingle.json)

## 精确答案和达到上界的走法

列 A–G 从左到右，行 1–7 从上到下。表中每行要求恰好走指定步数。

| 实际移动 | 编号点 | 最多覆盖 | 一条达到最大值的路线 |
|---:|---:|---:|---|
| 9 | 10 | 41 | A1 G1 G6 C2 F2 B6 E6 A2 A7 G7 |
| 10 | 11 | 40 | C5 E7 B7 F3 F6 B2 E2 A6 A1 G1 G6 |
| 11 | 12 | 42 | B5 B3 E6 A6 A1 G1 G6 C2 F2 D4 G7 C7 |
| 12 | 13 | 43 | C5 B5 B3 E6 A6 A1 G1 G6 C2 F2 D4 G7 C7 |
| 13 | 14 | 45 | A1 G1 G6 C2 F2 F4 E3 C5 B4 B6 E6 A2 A7 G7 |
| 14 | 15 | 44 | B4 C5 A7 B7 D7 G7 G5 G2 C6 F6 B2 E2 A6 A1 G1 |
| 20 | 21 | 49 | A1 A7 F7 B3 B6 D6 E5 G7 G4 G2 F3 F5 C2 E2 E3 G1 D1 B1 B2 D4 C5 |

最后一行的步长是 6、5、4、3、2、1、2、3、2、1、2、3、2、1、2、3、2、1、2、1。它们的和为 48，再加上起点即为 49 格。恰好走更多步有时会降低最大覆盖。例如走 10 次时，步长的奇偶性交替，总和一定为奇数，覆盖格数一定为偶数。

## 最优性的两个独立计算证明

两个程序都回答同一判定问题：恰好走 k 次，能否覆盖至少 T 格？对前六行分别验证表值为 YES、表值加一为 NO。对于满铺，逐一验证 1 至 19 次为 NO、20 次为 YES。零次只覆盖起点。

**forward.cpp** 从起点逐步延长路径。起点按棋盘反射选代表，首次尝试所有合法长度，随后严格尝试上次长度加一或减一。每条有向线段用位集合记录途中格与终点，和已访集合有交即弃。只依赖上次长度、剩余步数的动态规划给出新增格数的上下界，忽略几何限制只会放宽界。剩余步长的奇偶性依次交替。所有后续方格必须在从当前位置经未访问方格的八邻域可达分量之内。这三个必要条件只排除无法达到阈值的状态。

**length_words.cpp** 先列出所有合法长度序列，再放到棋盘上。序列的和就是新增覆盖数；保留该和在 T−1 与 48 之间的序列。倒序给出同一条路径的反向行走，两者只需检查一个。先放第一条最长线段，棋盘的八种对称保证可将其方向选为向右或向右下。然后从该线段向路径两端扩展，每次优先选择可行方向较少的一端，逐一尝试那一端所有无碰撞摆法。任何完整解都包含一个这样的中心摆法，每次都能沿该完整解继续，因此搜索完备。这个程序没有采用正向搜索的分量和长度动态规划剪枝。

在最难的 19 次满铺否定判定中，正向程序检查了 1,134,865,705 个递归状态。长度序列程序独立检查了 1,496 个倒序规范代表和 66,717,888 个部分摆法。两者也各自产生了不同的 20 次满铺证人。

## 复现

从本目录运行以下命令。任一 C++17 的 GCC 或 Clang 均可编译。程序 YES 行末给出证人，格号为从零起算的 行号 × 7 + 列号。NO 行给出穷举计数。

```sh
c++ -std=c++17 -O3 length_words.cpp -o /tmp/chain-words
c++ -std=c++17 -O3 forward.cpp -o /tmp/chain-forward

for k in $(seq 1 20)
do
    /tmp/chain-words "$k" 49
    /tmp/chain-forward 7 7 "$k" 49
done

while read -r k maximum
do
    /tmp/chain-words "$k" "$maximum"
    /tmp/chain-words "$k" "$((maximum + 1))"
    /tmp/chain-forward 7 7 "$k" "$maximum"
    /tmp/chain-forward 7 7 "$k" "$((maximum + 1))"
done <<'CASES'
9 41
10 40
11 42
12 43
13 45
14 44
CASES
```

这些数值定理针对无障碍 7×7 棋盘。正向程序的前两个参数也可指定其他至多 63 格的矩形；本报告没有给出任意尺寸的最优次数通式。
