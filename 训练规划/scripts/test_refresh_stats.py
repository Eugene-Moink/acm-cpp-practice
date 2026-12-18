"""离线核对关键分页与单平台失败隔离。"""
import contextlib
import io
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
import refresh_stats as stats


class RefreshTests(unittest.TestCase):
    def test_atcoder_pagination_overlap(self):
        first = [{"id": n, "epoch_second": n, "result": "AC", "problem_id": "abc1_" + str(n)} for n in range(1, 501)]
        second = [first[-1], {"id": 501, "epoch_second": 501, "result": "AC", "problem_id": "abc2_a"}]
        urls = []
        def fetch(url, **kwargs):
            urls.append(url)
            if "history" in url:
                return [{"IsRated": True, "NewRating": 792}]
            return first if "from_second=0" in url else second
        with patch.object(stats, "get_json", side_effect=fetch), patch.object(stats.time, "sleep"):
            out = stats.at_stats()
        self.assertEqual(out["subs"], 501)
        self.assertEqual(out["ac"], 501)
        self.assertTrue(any("from_second=500" in url for url in urls))
        self.assertEqual(out["recent_submissions"][0]["id"], 501)

    def test_nowcoder_html_and_pagination(self):
        def row(sid, pid, verdict):
            cells = [str(sid), '<a href="/acm/problem/%s">A &amp; B</a>' % pid, verdict, "100", "1", "2", "3", "G++", "2026-12-14 12:00:00"]
            return "<tr>" + "".join("<td>" + c + "</td>" for c in cells) + "</tr>"
        page1 = '2 题已挑战 1 题已通过 2 次提交 <ul data-total="2"></ul>' + row(2, 7, "答案正确")
        page2 = row(1, 8, "答案错误")
        history = {"code": 0, "data": [{"rating": 731, "time": 1}]}
        with patch.object(stats, "get_json", return_value=history), patch.object(stats, "_read_url", side_effect=[page1.encode(), page2.encode()]), patch.object(stats.time, "sleep"):
            out = stats.nowcoder_stats()
        self.assertEqual(out["accepted_problems"], ["NC7"])
        self.assertEqual(out["recent_submissions"][0]["name"], "A & B")
        self.assertTrue(out["submissions_complete"])
        self.assertTrue(out["accepted_list_matches_count"])

    def test_platform_failure_still_archives_other_results(self):
        with tempfile.TemporaryDirectory() as folder:
            target = Path(folder) / "snapshot.json"
            with patch("sys.argv", ["refresh_stats.py", "--json", str(target)]), patch.object(stats, "cf_stats", side_effect=RuntimeError("offline")), patch.object(stats, "at_stats", return_value={"rating": 792}), patch.object(stats, "luogu_stats", return_value={"elo": 718}), patch.object(stats, "nowcoder_stats", return_value={"rating": 731}), patch.object(stats, "local_recent", return_value={}), contextlib.redirect_stdout(io.StringIO()):
                code = stats.main()
            out = json.loads(target.read_text(encoding="utf-8"))
        self.assertEqual(code, 2)
        self.assertEqual(out["refresh_status"], "partial")
        self.assertEqual(out["failed_platforms"], ["cf"])
        self.assertEqual(out["nowcoder"]["rating"], 731)


if __name__ == "__main__":
    unittest.main()
