"""每月末重抓训练数据（Codeforces + AtCoder），输出可直接贴进 01/04 的数字。

用法：
    python refresh_stats.py            # 打印 markdown 片段
    python refresh_stats.py --json out.json

洛谷：接口不需要登录，但首次请求会 302 自跳并要求带上初始化 Cookie（C3VK 等）。
必须用 CookieJar 建 opener，否则会陷入 302 循环——这就是旧版“接口要登录”的真实原因。

依赖：Python 3.8+ 标准库，无需第三方包。首次运行会缓存 problemset（约 2 MB）到
      %TEMP%\\cf-calib\\problems.json，之后走缓存；加 --refresh 强制重下。
"""

import argparse
import collections
import http.cookiejar
import json
import os
import sys
import tempfile
import time
import urllib.request

CF_HANDLE = "X_moink"
AT_HANDLE = "Morgann"
LUOGU_UID = "1887785"
CACHE = os.path.join(tempfile.gettempdir(), "cf-calib")
UA = {"User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) Chrome/126 Safari/537.36"}


def get_json(url, timeout=120):
    req = urllib.request.Request(url, headers=UA)
    with urllib.request.urlopen(req, timeout=timeout) as resp:
        return json.loads(resp.read().decode("utf-8"))


def load_problemset(refresh=False):
    os.makedirs(CACHE, exist_ok=True)
    path = os.path.join(CACHE, "problems.json")
    if refresh or not os.path.exists(path):
        print("downloading problemset ...", file=sys.stderr)
        req = urllib.request.Request("https://codeforces.com/api/problemset.problems", headers=UA)
        with urllib.request.urlopen(req, timeout=180) as resp:
            open(path, "wb").write(resp.read())
    return {(p["contestId"], p["index"]): p for p in json.load(open(path, encoding="utf-8"))["result"]["problems"]}


def cf_stats(refresh=False):
    info = get_json(f"https://codeforces.com/api/user.info?handles={CF_HANDLE}")["result"][0]
    hist = get_json(f"https://codeforces.com/api/user.rating?handle={CF_HANDLE}")["result"]
    subs = get_json(f"https://codeforces.com/api/user.status?handle={CF_HANDLE}&from=1&count=10000")["result"]
    pr = load_problemset(refresh)

    per = collections.defaultdict(list)
    for s in subs:
        if s["problem"].get("contestId"):
            per[(s["problem"]["contestId"], s["problem"]["index"])].append(s)

    first_ok = {k: min(x["creationTimeSeconds"] for x in v if x.get("verdict") == "OK")
                for k, v in per.items() if any(x.get("verdict") == "OK" for x in v)}

    buckets = collections.Counter()
    for k in first_ok:
        r = (pr.get(k) or {}).get("rating")
        buckets[r // 100 * 100 if r else "unrated"] += 1

    monthly = {}
    for k, t in first_ok.items():
        m = time.strftime("%Y-%m", time.gmtime(t))
        d = monthly.setdefault(m, {"ac": 0, "one": 0, "ge1400": 0})
        d["ac"] += 1
        if len(per[k]) == 1:
            d["one"] += 1
        if ((pr.get(k) or {}).get("rating") or 0) >= 1400:
            d["ge1400"] += 1

    verdicts = collections.Counter(s.get("verdict") for s in subs)
    tags = collections.Counter()
    for k in first_ok:
        for t in (pr.get(k) or {}).get("tags") or []:
            tags[t] += 1

    return {
        "rating": info["rating"],
        "max_rating": info["maxRating"],
        "rank": info["rank"],
        "contests": len(hist),
        "subs": len(subs),
        "ok": verdicts["OK"],
        "ac": len(first_ok),
        "one_ac": sum(1 for k in first_ok if len(per[k]) == 1),
        "rated_ac": sum(v for k, v in buckets.items() if k != "unrated"),
        "ge1400": sum(v for k, v in buckets.items() if k != "unrated" and k >= 1400),
        "ge1500": sum(v for k, v in buckets.items() if k != "unrated" and k >= 1500),
        "buckets": {str(k): v for k, v in sorted(buckets.items(), key=lambda kv: str(kv[0]))},
        "verdicts": dict(verdicts),
        "tags": tags.most_common(12),
        "monthly": dict(sorted(monthly.items())),
        "last_contests": [
            {"date": time.strftime("%Y-%m-%d", time.gmtime(h["ratingUpdateTimeSeconds"])),
             "name": h["contestName"], "old": h["oldRating"], "new": h["newRating"], "rank": h["rank"]}
            for h in hist[-8:]
        ],
        "recent_ratings": [h["newRating"] for h in hist[-8:]],
    }


def at_stats():
    out = {}
    hist = get_json(f"https://atcoder.jp/users/{AT_HANDLE}/history/json")
    rated = [h["NewRating"] for h in hist if h.get("IsRated")]
    out["contests"] = len(hist)
    out["rated"] = len(rated)
    out["rating"] = rated[-1] if rated else None
    out["max_rating"] = max(rated) if rated else None
    out["last5"] = [(h.get("ContestName"), h.get("OldRating"), h.get("NewRating"), h.get("Performance"))
                    for h in hist[-5:]]
    try:
        subs = get_json(f"https://kenkoooo.com/atcoder/atcoder-api/v3/user/submissions?user={AT_HANDLE}&from_second=0", timeout=30)
    except Exception as exc:
        out["submissions_error"] = f"{type(exc).__name__}: {exc}"
        return out
    ac_problems = {s["problem_id"] for s in subs if s["result"] == "AC"}
    pos = collections.Counter()
    abc = collections.defaultdict(set)
    for pid in ac_problems:
        if pid.startswith("abc"):
            num, _, tail = pid[3:].partition("_")
            if num.isdigit():
                abc[int(num)].add(tail[0].upper())
                pos[tail[0].upper()] += 1
    out["subs"] = len(subs)
    out["ac"] = len(ac_problems)
    out["pos"] = dict(sorted(pos.items()))
    out["recent_abc"] = {"ABC%d" % n: "".join(sorted(v)) for n, v in sorted(abc.items()) if n >= max(abc) - 11}
    return out


def luogu_stats():
    """洛谷需先收下初始化 Cookie，否则同一 URL 会 302 自跳成循环。"""
    jar = http.cookiejar.CookieJar()
    opener = urllib.request.build_opener(urllib.request.HTTPCookieProcessor(jar))
    opener.open(urllib.request.Request("https://www.luogu.com.cn/", headers=UA), timeout=30).read()
    req = urllib.request.Request(
        f"https://www.luogu.com.cn/api/user/info/{LUOGU_UID}", headers=UA)
    user = json.loads(opener.open(req, timeout=30).read().decode("utf-8"))["user"]
    elo = user.get("elo") or {}
    stamp = elo.get("time")
    return {
        "name": user.get("name"),
        "elo": user.get("eloValue") or elo.get("rating"),
        "elo_date": time.strftime("%Y-%m-%d", time.gmtime(stamp)) if stamp else None,
        "passed": user.get("passedProblemCount"),
        "submitted": user.get("submittedProblemCount"),
        "ranking": user.get("ranking"),
    }


def local_recent(repo, days=14):
    """扫仓库里近 N 天改过的 .cpp，给出「最近在做什么题」的构成。"""
    import glob, re, collections
    cutoff = time.time() - days * 86400
    files = []
    for pat in (os.path.join(repo, "*.cpp"), os.path.join(repo, "做题", "*", "*.cpp")):
        for f in glob.glob(pat):
            if os.path.getmtime(f) >= cutoff:
                files.append((os.path.getmtime(f), f))
    files.sort()
    cat = collections.Counter()
    rows = []
    for mt, f in files:
        name = os.path.basename(f)[:-4]
        if re.fullmatch(r"\d+[A-Z]\d*", name):
            c = "CF"
        elif name.startswith(("abc", "arc", "agc", "joi", "abl", "jsc", "key", "pan", "sum", "ten", "dwa", "div")):
            c = name[:3]
        elif re.fullmatch(r"P\d+", name):
            c = "洛谷"
        else:
            c = "其它"
        cat[c] += 1
        rows.append((time.strftime("%m-%d %H:%M", time.localtime(mt)), name, c))
    return {"days": days, "count": len(files), "by_platform": dict(cat), "files": rows}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--json")
    ap.add_argument("--refresh", action="store_true")
    ap.add_argument("--repo", help="仓库根目录，默认取脚本所在目录的上上级")
    ap.add_argument("--days", type=int, default=14, help="本地做题统计回看天数")
    args = ap.parse_args()

    cf = cf_stats(args.refresh)
    at = at_stats()
    try:
        lg = luogu_stats()
    except Exception as exc:
        lg = {"error": f"{type(exc).__name__}: {exc}"}
    repo = args.repo or os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
    loc = local_recent(repo, args.days) if os.path.isdir(repo) else None
    res = {"cf": cf, "at": at, "luogu": lg, "local": loc, "pulled_at": time.strftime("%Y-%m-%d %H:%M")}

    if args.json:
        json.dump(res, open(args.json, "w", encoding="utf-8"), ensure_ascii=False, indent=1)

    line = "=" * 70
    print(line)
    print(f"抓取时间 {res['pulled_at']}")
    print(line)
    print(f"CF  rating {cf['rating']}（最高 {cf['max_rating']}，{cf['rank']}）· {cf['contests']} 场 rated")
    print(f"    {cf['subs']} 条提交 / {cf['ok']} OK / {cf['ac']} 道 AC 题")
    print(f"    一次 AC {cf['one_ac']}/{cf['ac']} = {cf['one_ac'] / cf['ac']:.1%}")
    print(f"    ≥1400 {cf['ge1400']} 道（{cf['ge1400'] / cf['rated_ac']:.1%}）· ≥1500 {cf['ge1500']} 道")
    print("    难度分布: " + "  ".join(f"{k}:{v}" for k, v in cf["buckets"].items()))
    print("    判题结果: " + "  ".join(f"{k}:{v}" for k, v in cf["verdicts"].items()))
    print("    标签前 12: " + " · ".join(f"{t} {c}" for t, c in cf["tags"]))
    print("    近 8 场:")
    for c in cf["last_contests"]:
        print(f"      {c['date']}  {c['old']} → {c['new']}  rank {c['rank']}  {c['name'][:52]}")
    print("    月度:")
    for m, d in cf["monthly"].items():
        print(f"      {m}  新 AC {d['ac']:3d}  一次过 {d['one']:3d}（{d['one'] / d['ac']:.0%}）  ≥1400 {d['ge1400']}")
    print()
    print(f"AT  {at['rating']}（最高 {at['max_rating']}）· {at['contests']} 场（{at['rated']} rated）")
    if "subs" in at:
        print(f"    {at['subs']} 条提交 / {at['ac']} 道 AC；题位 " + " ".join(f"{k}{v}" for k, v in at["pos"].items()))
    else:
        print(f"    提交统计未更新：{at.get('submissions_error', 'unknown error')}")
    print("    近 5 场:")
    for name, old, new, perf in at["last5"]:
        print(f"      {old} → {new}  perf {perf}  {str(name)[:56]}")
    if "recent_abc" in at:
        print("    近 12 场 ABC 题位: " + "  ".join(f"{k} {v}" for k, v in at["recent_abc"].items()))
    print()
    if loc:
        print(f"本地做题（近 {loc['days']} 天改过的 .cpp）：{loc['count']} 道")
        print("    构成: " + "  ".join(f"{k} {v}" for k, v in sorted(loc["by_platform"].items(), key=lambda kv: -kv[1])))
        for d, name, c in loc["files"]:
            print(f"      {d}  [{c}] {name}")
        print("    提示：这里只有文件名，没有官方 rating；新场次的真题通常还没挂分。")
    print()
    print("洛谷：")
    if "error" in lg:
        print(f"    未更新：{lg['error']}")
    else:
        print(f"    等级分 {lg['elo']}（{lg['elo_date']} 达成）· 排名 {lg['ranking']}")
        print(f"    通过 {lg['passed']} 题 / 提交 {lg['submitted']} 题")



if __name__ == "__main__":
    main()
