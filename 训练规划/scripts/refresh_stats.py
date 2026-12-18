"""刷新 Codeforces、AtCoder、洛谷、牛客训练统计，并输出可归档的 JSON。

用法：
    python refresh_stats.py
    python refresh_stats.py --json out.json
    python refresh_stats.py --refresh --json out.json --days 14

依赖：Python 3.8+ 标准库，无需第三方包。
"""

import argparse
import collections
import http.cookiejar
import json
import os
import re
import html
import sys
import tempfile
import time
import urllib.request
from datetime import datetime, timedelta, timezone

CF_HANDLE = "X_moink"
AT_HANDLE = "Morgann"
LUOGU_UID = "1887785"
NOWCODER_UID = "308284897"
CACHE = os.path.join(tempfile.gettempdir(), "cf-calib")
UA = {"User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) Chrome/126 Safari/537.36"}
CHINA_TZ = timezone(timedelta(hours=8))
PROBLEMSET_URL = "https://codeforces.com/api/problemset.problems"


def china_now():
    return datetime.now(CHINA_TZ)


def _read_url(url, timeout=120, attempts=3, opener=None):
    """读取 URL；网络错误自动重试，最后抛出带 URL 的明确异常。"""
    last_error = None
    for attempt in range(1, attempts + 1):
        try:
            req = urllib.request.Request(url, headers=UA)
            open_func = opener.open if opener is not None else urllib.request.urlopen
            with open_func(req, timeout=timeout) as resp:
                return resp.read()
        except Exception as exc:
            last_error = exc
            if attempt < attempts:
                wait = 2 ** (attempt - 1)
                print(
                    "请求失败（第 %d/%d 次），%d 秒后重试：%s"
                    % (attempt, attempts, wait, exc),
                    file=sys.stderr,
                )
                time.sleep(wait)
    raise RuntimeError("请求失败 %s：%s" % (url, last_error)) from last_error


def get_json(url, timeout=120, attempts=3, opener=None):
    raw = _read_url(url, timeout=timeout, attempts=attempts, opener=opener)
    try:
        data = json.loads(raw.decode("utf-8"))
    except (UnicodeDecodeError, json.JSONDecodeError) as exc:
        raise RuntimeError("接口返回的不是有效 UTF-8 JSON：%s" % url) from exc
    if isinstance(data, dict) and data.get("status") == "FAILED":
        raise RuntimeError("接口返回失败：%s：%s" % (url, data.get("comment", "unknown error")))
    return data


def _write_bytes_atomic(path, content):
    parent = os.path.dirname(os.path.abspath(path))
    os.makedirs(parent, exist_ok=True)
    fd, tmp_path = tempfile.mkstemp(prefix=".refresh-", suffix=".tmp", dir=parent)
    try:
        with os.fdopen(fd, "wb") as fh:
            fh.write(content)
        os.replace(tmp_path, path)
    except Exception:
        try:
            os.remove(tmp_path)
        except OSError:
            pass
        raise


def _load_problemset_cache(path):
    try:
        with open(path, encoding="utf-8") as fh:
            data = json.load(fh)
        problems = data["result"]["problems"]
        if not isinstance(problems, list):
            raise ValueError("result.problems 不是列表")
        return {(p.get("contestId"), p.get("index")): p for p in problems if p.get("contestId")}
    except (OSError, ValueError, KeyError, TypeError, json.JSONDecodeError):
        return None


def load_problemset(refresh=False):
    os.makedirs(CACHE, exist_ok=True)
    path = os.path.join(CACHE, "problems.json")
    if not refresh:
        cached = _load_problemset_cache(path)
        if cached is not None:
            return cached

    print("正在下载 Codeforces problemset ...", file=sys.stderr)
    raw = _read_url(PROBLEMSET_URL, timeout=180, attempts=3)
    try:
        data = json.loads(raw.decode("utf-8"))
        problems = data["result"]["problems"]
        if not isinstance(problems, list):
            raise ValueError("result.problems 不是列表")
    except (UnicodeDecodeError, json.JSONDecodeError, KeyError, TypeError, ValueError) as exc:
        raise RuntimeError("Codeforces problemset 返回格式异常") from exc
    _write_bytes_atomic(path, raw)
    return {(p.get("contestId"), p.get("index")): p for p in problems if p.get("contestId")}


def _safe_rating(value):
    try:
        return int(value)
    except (TypeError, ValueError):
        return None


def cf_stats(refresh=False):
    info_list = get_json("https://codeforces.com/api/user.info?handles=" + CF_HANDLE)["result"]
    if not info_list:
        raise RuntimeError("Codeforces user.info 没有返回用户数据")
    info = info_list[0]
    hist = get_json("https://codeforces.com/api/user.rating?handle=" + CF_HANDLE)["result"]
    subs = []
    while True:
        page = get_json(
            "https://codeforces.com/api/user.status?handle=%s&from=%d&count=10000"
            % (CF_HANDLE, len(subs) + 1)
        )["result"]
        subs.extend(page)
        if len(page) < 10000:
            break
        time.sleep(2)
    problemset = load_problemset(refresh)

    per = collections.defaultdict(list)
    for submission in subs:
        problem = submission.get("problem") or {}
        contest_id = problem.get("contestId")
        index = problem.get("index")
        if contest_id is not None and index is not None:
            per[(contest_id, index)].append(submission)

    first_ok = {}
    for key, attempts in per.items():
        ok_times = [
            x.get("creationTimeSeconds")
            for x in attempts
            if x.get("verdict") == "OK" and x.get("creationTimeSeconds") is not None
        ]
        if ok_times:
            first_ok[key] = min(ok_times)

    buckets = collections.Counter()
    for key in first_ok:
        rating = _safe_rating((problemset.get(key) or {}).get("rating"))
        buckets[rating // 100 * 100 if rating else "unrated"] += 1

    monthly = {}
    for key, timestamp in first_ok.items():
        month = time.strftime("%Y-%m", time.gmtime(timestamp))
        item = monthly.setdefault(month, {"ac": 0, "one": 0, "ge1400": 0})
        item["ac"] += 1
        if len(per[key]) == 1:
            item["one"] += 1
        rating = _safe_rating((problemset.get(key) or {}).get("rating")) or 0
        if rating >= 1400:
            item["ge1400"] += 1

    verdicts = collections.Counter(s.get("verdict") for s in subs)
    tags = collections.Counter()
    for key in first_ok:
        for tag in (problemset.get(key) or {}).get("tags") or []:
            tags[tag] += 1

    rated_ac = sum(value for key, value in buckets.items() if key != "unrated")
    ge1400 = sum(value for key, value in buckets.items() if key != "unrated" and key >= 1400)
    ge1500 = sum(value for key, value in buckets.items() if key != "unrated" and key >= 1500)

    return {
        "handle": CF_HANDLE,
        "source": "https://codeforces.com/api/user.status?handle=" + CF_HANDLE,
        "submissions_complete": True,
        "completeness_scope": "Codeforces user.status 当前公开接口记录",
        "accepted_problems": ["%s%s" % key for key in sorted(first_ok)],
        "recent_submissions": [
            {"id": s.get("id"), "problem": "%s%s" % (s.get("problem", {}).get("contestId", ""), s.get("problem", {}).get("index", "")),
             "verdict": s.get("verdict"), "time": s.get("creationTimeSeconds")}
            for s in subs[:30]
        ],
        "rating": _safe_rating(info.get("rating")),
        "max_rating": _safe_rating(info.get("maxRating")),
        "rank": info.get("rank") or "unrated",
        "rating_history": hist,
        "submissions": subs,
        "problem_metadata": {"%s%s" % key: problemset.get(key, {}) for key in per},
        "contests": len(hist),
        "subs": len(subs),
        "ok": verdicts.get("OK", 0),
        "ac": len(first_ok),
        "one_ac": sum(1 for key in first_ok if len(per[key]) == 1),
        "rated_ac": rated_ac,
        "ge1400": ge1400,
        "ge1500": ge1500,
        "buckets": {str(key): value for key, value in sorted(buckets.items(), key=lambda kv: str(kv[0]))},
        "verdicts": dict(verdicts),
        "tags": tags.most_common(12),
        "monthly": dict(sorted(monthly.items())),
        "last_contests": [
            {
                "date": time.strftime("%Y-%m-%d", time.gmtime(item["ratingUpdateTimeSeconds"])),
                "name": item["contestName"],
                "old": item["oldRating"],
                "new": item["newRating"],
                "rank": item["rank"],
            }
            for item in hist[-8:]
            if item.get("ratingUpdateTimeSeconds") is not None
        ],
        "recent_ratings": [item.get("newRating") for item in hist[-8:]],
    }


def at_stats():
    hist = get_json("https://atcoder.jp/users/%s/history/json" % AT_HANDLE)
    rated = [item["NewRating"] for item in hist if item.get("IsRated") and item.get("NewRating") is not None]
    out = {
        "contests": len(hist),
        "rating_history": hist,
        "rated": len(rated),
        "rating": rated[-1] if rated else None,
        "max_rating": max(rated) if rated else None,
        "last5": [
            (item.get("ContestName"), item.get("OldRating"), item.get("NewRating"), item.get("Performance"))
            for item in hist[-5:]
        ],
    }
    try:
        subs_by_id = {}
        cursor = 0
        while True:
            page = get_json(
                "https://kenkoooo.com/atcoder/atcoder-api/v3/user/submissions?user=%s&from_second=%d"
                % (AT_HANDLE, cursor), timeout=30, attempts=3,
            )
            if not isinstance(page, list):
                raise RuntimeError("AtCoder Problems 提交接口未返回列表")
            before = len(subs_by_id)
            subs_by_id.update({s["id"]: s for s in page})
            if len(page) < 500:
                break
            next_cursor = max(s["epoch_second"] for s in page)
            if next_cursor <= cursor and len(subs_by_id) == before:
                raise RuntimeError("提交分页无法前进，不能声明全量统计")
            cursor = next_cursor
            time.sleep(1)
        subs = sorted(subs_by_id.values(), key=lambda s: s["epoch_second"])
    except Exception as exc:
        out["submissions_error"] = "%s: %s" % (type(exc).__name__, exc)
        return out

    ac_problems = {s["problem_id"] for s in subs if s.get("result") == "AC" and s.get("problem_id")}
    pos = collections.Counter()
    abc = collections.defaultdict(set)
    for problem_id in ac_problems:
        if not problem_id.startswith("abc"):
            continue
        number, _, tail = problem_id[3:].partition("_")
        if number.isdigit() and tail:
            abc[int(number)].add(tail[0].upper())
            pos[tail[0].upper()] += 1
    out["submissions"] = subs
    out["subs"] = len(subs)
    out["ac"] = len(ac_problems)
    out["handle"] = AT_HANDLE
    out["submissions_source"] = "https://kenkoooo.com/atcoder/atcoder-api/v3/user/submissions"
    out["submissions_complete"] = True
    out["completeness_scope"] = "AtCoder Problems 当前索引，不保证已同步至今天"
    out["coverage_note"] = "AtCoder Problems 第三方索引，可能延迟；不是官方实时全站提交。"
    out["latest_submission_at"] = datetime.fromtimestamp(subs[-1]["epoch_second"], CHINA_TZ).isoformat() if subs else None
    out["accepted_problems"] = sorted(ac_problems)
    out["recent_submissions"] = [
        {k: s.get(k) for k in ("id", "problem_id", "contest_id", "result", "epoch_second")}
        for s in reversed(subs[-30:])
    ]
    out["pos"] = dict(sorted(pos.items()))
    if abc:
        latest = max(abc)
        out["recent_abc"] = {
            "ABC%d" % number: "".join(sorted(letters))
            for number, letters in sorted(abc.items())
            if number >= latest - 11
        }
    else:
        out["recent_abc"] = {}
    return out


def luogu_stats():
    """洛谷需先收下初始化 Cookie，否则同一 URL 会 302 自跳成循环。"""
    jar = http.cookiejar.CookieJar()
    opener = urllib.request.build_opener(urllib.request.HTTPCookieProcessor(jar))
    _read_url("https://www.luogu.com.cn/", timeout=30, attempts=3, opener=opener)
    data = get_json(
        "https://www.luogu.com.cn/api/user/info/%s" % LUOGU_UID,
        timeout=30,
        attempts=3,
        opener=opener,
    )
    user = data.get("user") or {}
    elo = user.get("elo") or {}
    timestamp = elo.get("time")
    out = {
        "uid": LUOGU_UID,
        "name": user.get("name"),
        "elo": user.get("eloValue") if user.get("eloValue") is not None else elo.get("rating"),
        "elo_date": datetime.fromtimestamp(timestamp, CHINA_TZ).strftime("%Y-%m-%d") if timestamp else None,
        "passed": user.get("passedProblemCount"),
        "submitted": user.get("submittedProblemCount"),
        "ranking": user.get("ranking"),
    }
    try:
        source = "https://www.luogu.com.cn/user/%s/practice" % LUOGU_UID
        page = _read_url(source, timeout=30, opener=opener).decode("utf-8")
        match = re.search(r'<script id="lentille-context" type="application/json">(.*?)</script>', page, re.S)
        if not match:
            raise RuntimeError("洛谷练习页未找到 lentille-context")
        practice = json.loads(match.group(1))["data"]
        passed = practice["passed"]
        out["accepted_problem_details"] = passed
        out["not_accepted_problem_details"] = practice["submitted"]
        out["rating_history"] = practice.get("elo", [])
        out["accepted_problems"] = sorted({p["pid"] for p in passed})
        out["not_accepted_problems"] = sorted({p["pid"] for p in practice["submitted"]})
        out["difficulty_buckets"] = dict(collections.Counter(str(p.get("difficulty")) for p in passed))
        out["practice_source"] = source
        out["accepted_list_matches_count"] = len(out["accepted_problems"]) == out["passed"]
        out["coverage_note"] = "公开已通过题单与未通过题单；没有逐次提交的时间、判题和首次 AC 时间。"
    except Exception as exc:
        out["practice_error"] = str(exc)
    return out


def _plain_text(value):
    return " ".join(html.unescape(re.sub(r"<[^>]+>", " ", value)).split())


def _nowcoder_rows(page):
    rows = []
    for row in re.findall(r"<tr\b[^>]*>(.*?)</tr>", page, re.S):
        cells = re.findall(r"<td\b[^>]*>(.*?)</td>", row, re.S)
        if len(cells) < 9:
            continue
        problem = re.search(r"/acm/problem/(\d+)", cells[1])
        if not problem:
            raise RuntimeError("牛客提交行缺少公开题号，解析规则可能变化")
        rows.append({"id": int(_plain_text(cells[0])), "problem_id": "NC" + problem.group(1),
                     "name": _plain_text(cells[1]), "verdict": _plain_text(cells[2]),
                     "score": _plain_text(cells[3]), "time": _plain_text(cells[8])})
    return rows


def nowcoder_stats():
    source = "https://ac.nowcoder.com/acm/contest/profile/%s" % NOWCODER_UID
    history = get_json("https://ac.nowcoder.com/acm/contest/rating-history?uid=" + NOWCODER_UID, timeout=30)
    if history.get("code") != 0 or not isinstance(history.get("data"), list):
        raise RuntimeError("牛客 rating-history 返回异常")
    hist = sorted(history["data"], key=lambda h: h["time"])
    out = {"uid": NOWCODER_UID, "source": source,
           "rating": _safe_rating(hist[-1]["rating"]) if hist else None,
           "max_rating": max((_safe_rating(h["rating"]) for h in hist), default=None),
           "rated_contests": len(hist), "rating_history": hist, "last_contests": hist[-8:]}
    try:
        page = _read_url(source + "/practice-coding?pageSize=100&page=1", timeout=30).decode("utf-8")
        text = _plain_text(page)
        for field, label in (("attempted", "题已挑战"), ("passed", "题已通过"), ("subs", "次提交")):
            match = re.search(r"(\d+)\s*" + label, text)
            if not match:
                raise RuntimeError("牛客练习页缺少 " + label)
            out[field] = int(match.group(1))
        total = re.search(r'data-total="(\d+)"', page)
        if not total:
            raise RuntimeError("牛客练习页缺少总页数，不能声明全量")
        rows = _nowcoder_rows(page)
        seen = {row["id"] for row in rows}
        for number in range(2, int(total.group(1)) + 1):
            time.sleep(0.3)
            page = _read_url(source + "/practice-coding?pageSize=100&page=%d" % number, timeout=30).decode("utf-8")
            batch = _nowcoder_rows(page)
            if not batch or any(row["id"] in seen for row in batch):
                raise RuntimeError("牛客分页为空或重复，不能声明全量")
            seen.update(row["id"] for row in batch)
            rows.extend(batch)
        accepted = sorted({row["problem_id"] for row in rows if row["verdict"] == "答案正确"})
        out.update({"accepted_problems": accepted, "recent_submissions": rows[:30],
                    "submissions": rows, "fetched_submissions": len(rows), "submissions_complete": len(rows) == out["subs"],
                    "accepted_list_matches_count": len(accepted) == out["passed"],
                    "coverage_note": "仅公开 TA的练习/编程题，不能等同于含所有比赛、私有比赛及其他题型的全站总数。"})
    except Exception as exc:
        out["practice_error"] = str(exc)
    return out


def local_recent(repo, days=14):
    """扫仓库里近 N 天改过的 .cpp，给出最近训练的构成，不代表 AC 数。"""
    import glob
    import re

    cutoff = time.time() - days * 86400
    files = []
    for pattern in (os.path.join(repo, "*.cpp"), os.path.join(repo, "做题", "*", "*.cpp")):
        for path in glob.glob(pattern):
            try:
                modified = os.path.getmtime(path)
            except OSError:
                continue
            if modified >= cutoff:
                files.append((modified, path))
    files.sort()
    categories = collections.Counter()
    rows = []
    for modified, path in files:
        name = os.path.basename(path)[:-4]
        if re.fullmatch(r"\d+[A-Z]\d*", name):
            category = "CF"
        elif name.startswith(("abc", "arc", "agc", "joi", "abl", "jsc", "key", "pan", "sum", "ten", "dwa", "div")):
            category = name[:3]
        elif re.fullmatch(r"P\d+", name):
            category = "洛谷"
        else:
            category = "其它"
        categories[category] += 1
        rows.append((datetime.fromtimestamp(modified, CHINA_TZ).strftime("%m-%d %H:%M"), name, category))
    return {
        "days": days,
        "count": len(files),
        "by_platform": dict(categories),
        "files": rows,
    }


def _write_json(path, data):
    parent = os.path.dirname(os.path.abspath(path))
    os.makedirs(parent, exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(data, fh, ensure_ascii=False, indent=1)
        fh.write("\n")


def _print_report(result):
    print("抓取时间 %s（UTC+8）" % result["pulled_at"])
    for platform in ("cf", "at", "luogu", "nowcoder"):
        item = result[platform]
        print("\n[%s]" % platform)
        if "error" in item:
            print("读取失败：" + item["error"])
            continue
        for key in ("rating", "max_rating", "elo", "ac", "passed", "subs", "submitted",
                    "submissions_complete", "accepted_list_matches_count", "latest_submission_at",
                    "coverage_note", "practice_error", "submissions_error"):
            if key in item:
                print("  %s: %s" % (key, item[key]))
    print("\n平台有 error 或局部 error 时不得当作完整刷新；详见 JSON。")


def main():
    parser = argparse.ArgumentParser(description="刷新 Codeforces、AtCoder、洛谷、牛客训练统计")
    parser.add_argument("--json", help="输出 JSON 路径；父目录会自动创建")
    parser.add_argument("--refresh", action="store_true", help="强制重新下载 CF problemset")
    parser.add_argument("--repo", help="仓库根目录，默认取脚本所在目录的上上级")
    parser.add_argument("--days", type=int, default=14, help="本地做题统计回看天数")
    args = parser.parse_args()

    repo = args.repo or os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
    result = {"pulled_at": china_now().strftime("%Y-%m-%d %H:%M"),
              "local": local_recent(repo, args.days) if os.path.isdir(repo) else None}
    for name, fetch in (("cf", lambda: cf_stats(args.refresh)), ("at", at_stats),
                        ("luogu", luogu_stats), ("nowcoder", nowcoder_stats)):
        try:
            result[name] = fetch()
        except Exception as exc:
            result[name] = {"error": "%s: %s" % (type(exc).__name__, exc)}
    failures = [name for name in ("cf", "at", "luogu", "nowcoder")
                if any(key in result[name] for key in ("error", "practice_error", "submissions_error"))
                or result[name].get("submissions_complete") is False
                or result[name].get("accepted_list_matches_count") is False]
    result["refresh_status"] = "partial" if failures else "ok"
    result["failed_platforms"] = failures
    result["coverage_warnings"] = [
        "AtCoder 提交来自第三方索引，submissions_complete 仅指读完索引，不代表实时全量；最近时间见 at.latest_submission_at。",
        "洛谷只抓公开通过/未通过题单，未抓逐次提交；牛客仅抓公开编程练习，未合并所有比赛。",
        "所有平台的 AC 都无法证明独立完成，未 AC 也不保证未见题。",
    ]
    if args.json:
        _write_json(args.json, result)
    _print_report(result)
    return 2 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
