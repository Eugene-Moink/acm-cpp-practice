#!/usr/bin/env python3
"""检查训练规划目录的 Markdown、链接和 JSON 快照是否可用。"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[2]
TRAINING = ROOT / "训练规划"
REQUIRED_MARKDOWN = [
    TRAINING / "01_现状与目标.md",
    TRAINING / "02_蓝桥杯赛前执行计划.md",
    TRAINING / "04_度量表.md",
]
LINK_RE = re.compile(r"(?<!!)\[[^\]]+\]\(([^)]+)\)")
HEADING_RE = re.compile(r"^#{1,6}\s")
FENCE_RE = re.compile(r"^\s*(```|~~~)")
SCHEME_RE = re.compile(r"^[A-Za-z][A-Za-z0-9+.-]*:")


def read_utf8(path: Path, errors: list[str]) -> str | None:
    try:
        raw = path.read_bytes()
        text = raw.decode("utf-8")
    except UnicodeDecodeError as exc:
        errors.append(f"{path}: 不是有效 UTF-8（{exc}）")
        return None
    if raw.startswith(b"\xef\xbb\xbf"):
        errors.append(f"{path}: 含 UTF-8 BOM，建议保存为无 BOM UTF-8")
    return text


def check_text_format(path: Path, text: str, errors: list[str], warnings: list[str]) -> None:
    if not text.endswith("\n"):
        errors.append(f"{path}: 文件末尾缺少换行")
    if text.endswith("\n\n"):
        errors.append(f"{path}: 文件末尾有多余空行")
    if "\r\n" in text:
        warnings.append(f"{path}: 使用 CRLF，建议统一为 LF")

    lines = text.splitlines()
    in_fence = False
    previous = ""
    for number, line in enumerate(lines, 1):
        if FENCE_RE.match(line):
            in_fence = not in_fence
            previous = line
            continue
        if not in_fence and HEADING_RE.match(line) and number > 1:
            if previous.strip() and not HEADING_RE.match(previous):
                errors.append(f"{path}:{number}: 标题前缺少空行")
        if line.rstrip() != line:
            warnings.append(f"{path}:{number}: 行尾有空白")
        if line and line == previous:
            errors.append(f"{path}:{number}: 与上一行完全重复")
        previous = line

    if in_fence:
        errors.append(f"{path}: Markdown 代码围栏未闭合")


def check_links(path: Path, text: str, errors: list[str]) -> None:
    for match in LINK_RE.finditer(text):
        target = match.group(1).strip()
        if target.startswith("<") and target.endswith(">"):
            target = target[1:-1].strip()
        if not target or target.startswith("#") or SCHEME_RE.match(target):
            continue
        target = target.split("#", 1)[0].strip()
        if not target:
            continue
        target_path = (path.parent / unquote(target)).resolve()
        if not target_path.exists():
            line = text.count("\n", 0, match.start()) + 1
            errors.append(f"{path}:{line}: 本地链接目标不存在：{target}")


def main() -> int:
    errors: list[str] = []
    warnings: list[str] = []

    if not TRAINING.is_dir():
        print(f"FAIL: 找不到训练规划目录：{TRAINING}")
        return 1

    for required in REQUIRED_MARKDOWN:
        if not required.is_file():
            errors.append(f"缺少必需文档：{required}")

    markdown_files = sorted(TRAINING.glob("*.md")) + sorted((TRAINING / "附录").glob("*.md"))
    for path in markdown_files:
        text = read_utf8(path, errors)
        if text is None:
            continue
        check_text_format(path, text, errors, warnings)
        check_links(path, text, errors)

    json_files = sorted((TRAINING / "附录").glob("*.json"))
    for path in json_files:
        try:
            with path.open(encoding="utf-8") as fh:
                data = json.load(fh)
        except (OSError, UnicodeDecodeError, json.JSONDecodeError) as exc:
            errors.append(f"{path}: JSON 无法解析（{exc}）")
            continue
        if not isinstance(data, dict):
            errors.append(f"{path}: JSON 顶层应为对象")

    print(f"检查 Markdown：{len(markdown_files)} 个")
    print(f"检查 JSON：{len(json_files)} 个")
    for warning in warnings:
        print(f"WARN  {warning}")
    for error in errors:
        print(f"FAIL  {error}")

    if errors:
        print(f"\n结果：FAIL（{len(errors)} 个错误，{len(warnings)} 个警告）")
        return 1
    print(f"\n结果：PASS（0 个错误，{len(warnings)} 个警告）")
    return 0


if __name__ == "__main__":
    sys.exit(main())