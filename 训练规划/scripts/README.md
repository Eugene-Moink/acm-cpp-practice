# 训练统计工具

Python 3.8+ 标准库，无第三方依赖。在仓库根目录执行：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\训练规划\scripts\run_refresh.ps1 -Refresh
python -X utf8 .\训练规划\scripts\check_training_docs.py
python -X utf8 .\训练规划\scripts\test_refresh_stats.py
```

`-Refresh` 强制重下 CF 官方题库，检查选题 rating 时使用。`-Days 30` 回看本地 30 天源码；`-OutputPath` 可指定快照路径。默认按北京时间归档到 `训练规划/附录/最新做题统计_<日期>.json`。

## 账号与覆盖范围

| JSON 字段 | 账号 | rating 来源 | 做题数据 | 限制 |
|---|---|---|---|---|
| cf | X_moink | CF 官方 user.info / user.rating | user.status 全部分页，去重 AC 题号、近30次提交、官方题库难度 | 公开接口范围；AC 不表示独立完成 |
| at | Morgann | AtCoder 官方 history/json | AtCoder Problems 第三方提交索引全部分页；AC 题号与近30次提交 | 可能延迟。12-14 抓取最近索引时间为12-08；官方提交页匿名访问要求登录 |
| luogu | 1887785 | api/user/info 的等级分及时间 | 公开 /user/1887785/practice 题单，含通过/未通过与难度 | 不含逐次提交时间及判题；record/list 匿名访问为401 |
| nowcoder | 308284897 | 官方 rating-history | 公开 practice-coding 全部分页，编程练习通过题号、近30次提交、统计核对 | 不含所有比赛/私有比赛/其他题型，不能当作全站总数 |

账号取自原训练规划及 old/README.md，牛客公开主页昵称为 X_moink。更改账号请改 `refresh_stats.py` 顶部常量。

## 刷新结果与失败

- 单个平台失败仍继续其他平台，并写出带错误的快照；退出码 **2** 表示部分刷新，**0** 表示所配置公开来源读取成功。
- `refresh_status`、`failed_platforms` 表示接口/解析是否成功，不保证第三方索引实时；同时看 `coverage_warnings` 和最近提交时间。
- `submissions_complete=true` 只表示读完该来源。AtCoder 是第三方索引范围；牛客是公开编程练习范围，不能解释成实时全站全量。
- `accepted_list_matches_count` 核对抓到的题号和页面通过数。失败、缺字段或分页重复时不伪造零值。
- `accepted_problems` 可用于排除已 AC；无 AC 不能证明没读过题解，训练仍需手工标“已见”。
- CF / AtCoder 的提交分页避免旧脚本只抓前 10000 / 500 条；AtCoder 重叠时间戳按提交 ID 去重。
- CF 题库有缓存，复核评级时传 `-Refresh`，避免把旧缓存中的未定分当成现状。

## 统计口径

`AC` 为去重题数，`OK` 是通过提交数。洛谷 `submittedProblemCount` 是提交次数观测，不是未通过题单长度。牛客 `passed` 是公开编程练习通过数。跨平台题目可能重复，不能直接相加成独立题数。

`one_ac` 仅是“该题当前只有一次提交且通过”的近似，不是严格首提交 AC 率。源码修改时间/文件数不等于提交、AC 或训练小时。平台分数不换算蓝桥杯奖项。

## 自检范围

`check_training_docs.py` 检查 Markdown 格式、编码、本地链接和 JSON 可解析；不会验证训练内容、rating 正确性或网络可用性。`test_refresh_stats.py` 使用离线样本核对分页、计数和失败隔离；真实网络可用性以本次归档快照为证。

*2026-12-14：补牛客、洛谷题单、CF/AtCoder 分页、覆盖说明及部分失败退出码。*
