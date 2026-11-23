# 测试点一览

| # | 输入 | 输出 | 考察点 |
|---|------|------|--------|
| 1 | `zun yi` | No | 样例 1：国家级（遵义），须输出 No |
| 2 | `zhi jin` | Yes | 样例 2：省级（织金），Yes |
| 3 | `fu quan` | Yes | 省级 1/10：福泉 |
| 4 | `an shun` | Yes | 省级 2/10：安顺 |
| 5 | `si nan` | Yes | 省级 3/10：思南 |
| 6 | `an long` | Yes | 省级 4/10：安龙 |
| 7 | `da fang` | Yes | 省级 5/10：大方 |
| 8 | `pu ding` | Yes | 省级 6/10：普定 |
| 9 | `li ping` | Yes | 省级 7/10：黎平 |
| 10 | `shi qian` | Yes | 省级 8/10：石阡（题面里写成 shi qian，不是 shiqian） |
| 11 | `zhen feng` | Yes | 省级 9/10：贞丰，与国家级 zhen yuan 首词相同 |
| 12 | `zhen yuan` | No | 国家级（镇远），首词与贞丰相同，须 No |
| 13 | `long an` | No | 反序陷阱：an long 反过来，No |
| 14 | `nan si` | No | 反序陷阱：si nan 反过来，No |
| 15 | `fu an` | No | 单词命中陷阱：fu、an 都是某城首词，拼起来不是城名，No |
| 16 | `pu feng` | No | 交叉拼接陷阱：pu 取普定、feng 取贞丰，No |
| 17 | `zhi qian` | No | 交叉拼接陷阱：zhi 取织金、qian 取石阡，No |
| 18 | `zun feng` | No | 交叉拼接陷阱：zun 取遵义、feng 取贞丰，No |
| 19 | `a b` | No | 边界：|a|=|b|=1，No |
| 20 | `aaaaaa bbbbbb` | No | 边界：|a|=|b|=6（上界），No |
