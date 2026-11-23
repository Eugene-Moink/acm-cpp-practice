# -*- coding: utf-8 -*-
"""题目 A「贵州历史文化名城」测试数据生成器。

规则（来自题面）：
  省级历史文化名城共 10 座：福泉 fu quan、安顺 an shun、织金 zhi jin、思南 si nan、
  安龙 an long、大方 da fang、普定 pu ding、黎平 li ping、石阡 shi qian、贞丰 zhen feng。
  国家级（遵义 zun yi、镇远 zhen yuan）不算省级，必须输出 No。
  输入两个由单个空格分隔的小写字符串 a b（1 <= |a|,|b| <= 6），输出 Yes / No。

每个测试文件只有一组数据，所以一个 .in 就是一行。
确定性生成（无随机），重复运行结果完全一致。
"""
import os

# 省级历史文化名城（Yes 集合）
PROVINCIAL = [
    "fu quan", "an shun", "zhi jin", "si nan", "an long",
    "da fang", "pu ding", "li ping", "shi qian", "zhen feng",
]
# 国家级（本题必须判 No）
NATIONAL = ["zun yi", "zhen yuan"]

PROV = set(PROVINCIAL)

# 20 个测试点：编号 -> (输入, 说明)
# 1、2 为题面样例，其余按考察点排布。
CASES = [
    ("zun yi",    "样例 1：国家级（遵义），须输出 No"),
    ("zhi jin",   "样例 2：省级（织金），Yes"),
    ("fu quan",   "省级 1/10：福泉"),
    ("an shun",   "省级 2/10：安顺"),
    ("si nan",    "省级 3/10：思南"),
    ("an long",   "省级 4/10：安龙"),
    ("da fang",   "省级 5/10：大方"),
    ("pu ding",   "省级 6/10：普定"),
    ("li ping",   "省级 7/10：黎平"),
    ("shi qian",  "省级 8/10：石阡（题面里写成 shi qian，不是 shiqian）"),
    ("zhen feng", "省级 9/10：贞丰，与国家级 zhen yuan 首词相同"),
    ("zhen yuan", "国家级（镇远），首词与贞丰相同，须 No"),
    ("long an",   "反序陷阱：an long 反过来，No"),
    ("nan si",    "反序陷阱：si nan 反过来，No"),
    ("fu an",     "单词命中陷阱：fu、an 都是某城首词，拼起来不是城名，No"),
    ("pu feng",   "交叉拼接陷阱：pu 取普定、feng 取贞丰，No"),
    ("zhi qian",  "交叉拼接陷阱：zhi 取织金、qian 取石阡，No"),
    ("zun feng",  "交叉拼接陷阱：zun 取遵义、feng 取贞丰，No"),
    ("a b",       "边界：|a|=|b|=1，No"),
    ("aaaaaa bbbbbb", "边界：|a|=|b|=6（上界），No"),
]


def answer(line: str) -> str:
    return "Yes" if line in PROV else "No"


def main() -> None:
    here = os.path.dirname(os.path.abspath(__file__))
    data_dir = os.path.join(here, "data")
    os.makedirs(data_dir, exist_ok=True)

    rows = []
    for i, (line, note) in enumerate(CASES, 1):
        a, b = line.split(" ")
        assert 1 <= len(a) <= 6 and 1 <= len(b) <= 6, line
        assert a.islower() and b.islower() and a.isalpha() and b.isalpha(), line
        with open(os.path.join(data_dir, f"{i}.in"), "w", encoding="utf-8", newline="\n") as f:
            f.write(line + "\n")
        out = answer(line) + "\n"
        with open(os.path.join(data_dir, f"{i}.out"), "w", encoding="utf-8", newline="\n") as f:
            f.write(out)
        rows.append((i, line, out.strip(), note))

    # 洛谷测试点配置文件：重传数据时不用在网页上再点一遍时空/分值
    # 一个点 1000ms / 128MB / 5 分，20 点共 100 分
    cfg = []
    for i in range(1, len(rows) + 1):
        cfg.append(f"{i}.in:")
        cfg.append("  timeLimit: 1000")
        cfg.append("  memoryLimit: 128000")
        cfg.append("  score: 5")
    with open(os.path.join(data_dir, "config.yml"), "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(cfg) + "\n")

    lines = ["| # | 输入 | 输出 | 考察点 |", "|---|------|------|--------|"]
    lines += [f"| {i} | `{line}` | {out} | {note} |" for i, line, out, note in rows]
    table = "\n".join(lines)
    with open(os.path.join(here, "testpoints.md"), "w", encoding="utf-8", newline="\n") as f:
        f.write("# 测试点一览\n\n" + table + "\n")

    yes = sum(1 for _, _, out, _ in rows if out == "Yes")
    print(table)
    print(f"\n共 {len(rows)} 个测试点：Yes {yes} 个，No {len(rows) - yes} 个")


if __name__ == "__main__":
    main()
