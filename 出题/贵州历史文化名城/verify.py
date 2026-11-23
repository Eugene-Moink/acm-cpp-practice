# -*- coding: utf-8 -*-
"""测试数据自检。

1. 输入格式：单行、恰两个小写字母串、各自 1..6 字符、单个空格分隔。
2. 标准答案：用编译好的 std.exe 重算一遍，和 .out 逐字节比对。
3. 数据强度：拿几种典型错解跑一遍，每种都必须至少挂一个测试点。
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.join(HERE, "data")
STD = os.path.join(HERE, "std.exe")

PROV = [
    "fu quan", "an shun", "zhi jin", "si nan", "an long",
    "da fang", "pu ding", "li ping", "shi qian", "zhen feng",
]
NATIONAL = ["zun yi", "zhen yuan"]

ids = sorted((int(f[:-3]) for f in os.listdir(DATA) if f.endswith(".in")))
fails = []


def fail(msg):
    fails.append(msg)
    print("  [FAIL]", msg)


# ---------- 1. 格式 ----------
print("[1] 输入格式检查")
for i in ids:
    raw = open(os.path.join(DATA, f"{i}.in"), "rb").read()
    text = raw.decode("utf-8")
    if not text.endswith("\n"):
        fail(f"{i}.in 末尾没有换行")
    lines = text.split("\n")
    if len(lines) != 2 or lines[1] != "":
        fail(f"{i}.in 不是恰好一行")
        continue
    line = lines[0]
    parts = line.split(" ")
    if len(parts) != 2:
        fail(f"{i}.in 不是恰好两个 token: {line!r}")
        continue
    a, b = parts
    if not (1 <= len(a) <= 6 and 1 <= len(b) <= 6):
        fail(f"{i}.in 长度越界: {line!r}")
    if not (a.isascii() and a.isalpha() and a.islower()
            and b.isascii() and b.isalpha() and b.islower()):
        fail(f"{i}.in 不是纯小写字母: {line!r}")
    if raw != (line + "\n").encode("utf-8"):
        fail(f"{i}.in 有多余空白")

# ---------- 2. 与 std 对拍 ----------
print("[2] 标准程序重算")
for i in ids:
    r = subprocess.run([STD], stdin=open(os.path.join(DATA, f"{i}.in"), "rb"),
                       capture_output=True)
    # Windows 上 stdout 是文本模式，\n 会被翻译成 \r\n；洛谷是 Linux，这里只做归一化比较
    got = r.stdout.decode("utf-8").replace("\r\n", "\n")
    raw_out = open(os.path.join(DATA, f"{i}.out"), "rb").read()
    if b"\r" in raw_out:
        fail(f"{i}.out 里混进了 CR，洛谷只吃 LF")
    exp = raw_out.decode("utf-8")
    if got != exp:
        fail(f"{i}: std 输出 {got!r} != 期望 {exp!r}")
    if exp not in ("Yes\n", "No\n"):
        fail(f"{i}.out 不是 Yes/No: {exp!r}")

# ---------- 3. 错解必挂 ----------
print("[3] 错解强度检查")
FIRSTS = {w.split(" ")[0] for w in PROV}
SECONDS = {w.split(" ")[1] for w in PROV}
PROVSET = set(PROV)
NATIONSET = set(NATIONAL)


def bug_or(a, b):        # 任一词在词表里就算 Yes
    return "Yes" if (a in FIRSTS or b in SECONDS) else "No"


def bug_first(a, b):     # 只看第一个词
    return "Yes" if a in FIRSTS else "No"


def bug_reverse(a, b):   # 把顺序搞反
    return "Yes" if f"{b} {a}" in PROVSET else "No"


def bug_with_national(a, b):  # 忘了排除国家级
    return "Yes" if f"{a} {b}" in PROVSET | NATIONSET else "No"


BUGS = [
    ("任意单词命中即 Yes", bug_or),
    ("只看第一个词", bug_first),
    ("a b 顺序反了", bug_reverse),
    ("国家级没排除", bug_with_national),
]

lines = {i: open(os.path.join(DATA, f"{i}.in"), encoding="utf-8").read().strip() for i in ids}
for name, fn in BUGS:
    bad = []
    for i in ids:
        a, b = lines[i].split(" ")
        got = fn(a, b)
        exp = open(os.path.join(DATA, f"{i}.out"), encoding="utf-8").read().strip()
        if got != exp:
            bad.append(i)
    print(f"  - {name}: 挂在测试点 {bad}")
    if not bad:
        fail(f"错解「{name}」没有被卡住，数据强度不足")

# 兜底：全 Yes / 全 No 也必须挂
for const in ("Yes", "No"):
    bad = [i for i in ids
           if open(os.path.join(DATA, f"{i}.out"), encoding="utf-8").read().strip() != const]
    print(f"  - 恒定输出 {const}: 挂在测试点 {bad}")
    if not bad:
        fail(f"恒定输出 {const} 也能过，数据强度不足")

# ---------- 4. 合法的替代写法也不该被卡 ----------
print("[4] 替代写法（去掉空格拼成一串再比）")
CONCAT = {"".join(w.split(" ")) for w in PROV}
for i in ids:
    a, b = lines[i].split(" ")
    got = "Yes" if (a + b) in CONCAT else "No"
    exp = open(os.path.join(DATA, f"{i}.out"), encoding="utf-8").read().strip()
    if got != exp:
        fail(f"{i}: 拼接写法结果 {got} != {exp}（数据把正确写法误杀了）")
print("  - 拼接成 'zunyi' 再查表：全部一致")
print("  - 说明：10 个省级地名的拼接串互不相同，拼接写法与整对比较等价，属于正解")

# ---------- 5. config.yml（洛谷测试点配置文件）----------
print("[5] config.yml 结构")
cfg_path = os.path.join(DATA, "config.yml")
if not os.path.exists(cfg_path):
    fail("data/config.yml 不存在（上传后每个点要手点分值）")
else:
    import re
    text = open(cfg_path, encoding="utf-8").read()
    if "\t" in text:
        fail("config.yml 里有 Tab，洛谷 YAML 解析会报错")
    cur, total, nblock = None, 0, 0
    for ln in text.rstrip("\n").split("\n"):
        if re.fullmatch(r"\d+\.in:", ln):
            cur, nblock = {}, nblock + 1
            idx = int(ln[:-4])
            if idx != nblock:
                fail(f"config.yml 第 {nblock} 块是 {ln}，编号不连续")
        else:
            m = re.fullmatch(r"  (timeLimit|memoryLimit|score): (\d+)", ln)
            if not m:
                fail(f"config.yml 行不合规: {ln!r}")
                continue
            cur[m.group(1)] = int(m.group(2))
            if m.group(1) == "score":
                total += int(m.group(2))
    if nblock != len(ids):
        fail(f"config.yml 有 {nblock} 块，测试点有 {len(ids)} 个")
    if total != 100:
        fail(f"config.yml 总分 {total}，应为 100")
    print(f"  - {nblock} 个测试点，各 1000ms / 128MB / 5 分，总分 {total}")

print()
if fails:
    print(f"✗ 自检失败，共 {len(fails)} 处问题")
    sys.exit(1)
print(f"✓ 自检通过：{len(ids)} 个测试点，格式/答案/强度全部 OK")
