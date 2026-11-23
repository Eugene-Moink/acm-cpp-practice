# OJ Insight 组题包 → 可导入 JSON（2026-11-23 验证）

## 结论先说

**只能生成 `com.ojinsight.problem-set`（题单）格式，并且在应用里走「导入题单」入口。**
`com.ojinsight.generated-contest`（比赛）格式实测导不进去，不要再试。

## 为什么

OJ Insight 的 `oj-insight.exe` 里有两条独立命令：`import_generated_contest`（比赛）和题单导入。
两者的 schema 不同，入口不匹配就报「不是 OJ Insight 生成比赛 JSON」。
2026-11-23 实测：同一批题，比赛格式失败，题单格式成功。

## 复用步骤

1. 解压 `OJ-Insight-AI组题包-*.zip`，里面至少有 `CANDIDATES.json`、`PROFILE.md`、`CONSTRAINTS.md`、`GENERATED-CONTEST.schema.json`、`PROBLEM-SET.schema.json`。
2. 读 `CANDIDATES.json`：**顶层是数组**，每题固定 14 个字段：
   `canonicalId, platform, problemKey, problemId, name, url, difficulty, tags, trainingSuitability, observationDependency, implementationLoad, knowledgeDependency, interactive, outputOnly`
3. 结合 `PROFILE.md` 的知识轴挑 4–8 题，分配角色：
   `Warmup` 热身 / `Stable` 稳定输出 / `Core` 核心 / `Weakness` 补薄弱轴 / `Observation` 观察题 / `Stretch` 上限。
   注意 `PROFILE.md` 的难度分值**平台各自独立**，CF 与 AtCoder 不能直接比较或相减。
4. 输出题单 JSON，结构固定：

```json
{
  "schema": "com.ojinsight.problem-set",
  "schemaVersion": 1,
  "title": "…",
  "description": "…",
  "setType": "static",
  "tagVisibility": "after_ac",
  "problems": [
    { "problem": { …14 个字段原样复制… }, "role": "Warmup", "note": "可选说明" }
  ]
}
```

5. 关键约束：
   - `problems[].problem` **必须整对象复制**，不许改写、省略或补字段；`null` 字段要保留。
   - `platform` 只能是 `codeforces` / `atcoder` / `qoj`。
   - 文件写成**压缩单行 JSON、UTF-8 无 BOM、扩展名 `.json`**。
6. 在 OJ Insight 里选「导入题单」，不要选「导入比赛」，也不要把 zip 当导入文件。

## 格式差异对照

| 字段 | 题单 `problem-set` | 比赛 `generated-contest` |
|---|---|---|
| schema | `com.ojinsight.problem-set` | `com.ojinsight.generated-contest` |
| 必填 | `schemaVersion, title, setType, tagVisibility, problems` | `schemaVersion, title, mode, durationMinutes, tagVisibility, problems` |
| 专有字段 | `setType: "static"` | `mode` / `durationMinutes` / `targetSolveRateMin` / `targetSolveRateMax` |
| 实测 | **能导入** | 导不进去 |

题单格式没有时长和目标完成率的字段，所以**计时、目标通过率要自己另外定**，文件里表达不了。

## 已知坑

- 组题包里的 `START-HERE.md` 要求「只返回一个 JSON、不要任何说明」。照做会导致用户看不到题目角色和包内问题，实际交付时仍应附带简短说明；文件本身保持纯 JSON 即可。
- 候选池难度可能整段集中在某一档（例如 2026-11-23 那包 CF 全是 1000），用它测不到更高一档，组题前先扫一遍难度分布。
- `PROFILE.md` 的「Solved evidence」为 0 或很小的知识轴是**未知，不是弱项**，不要据此判定短板。

## 验证方法（下次出问题先跑这个）

- JSON 能否解析：`Get-Content -Raw | ConvertFrom-Json`
- 有没有 BOM：读首 3 字节，应为 `7B`（`{`）而不是 `EF BB BF`
- 结构对不对：`schema` 等于 `com.ojinsight.problem-set`、`setType` 等于 `static`、每题 `problem` 的 14 字段齐全

*2026-11-23：基于一次成功导入（题单）和一次失败（比赛）记录。*
