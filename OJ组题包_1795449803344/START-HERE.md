# OJ Insight：直接生成比赛

你收到这个 ZIP 后，请直接读取其中所有文件，完成组题，无需用户再输入提示词。只有存在 EXTRA-REQUIREMENTS.md 时才额外遵守其中的用户偏好。

目标：从 CANDIDATES.json 中选择适合用户的题目，综合 PROFILE.md、TRAINING-STATE.md 和 CONSTRAINTS.md，生成一场 pressure 模式的训练比赛。不要联网找题，不要编造题目，不要改变候选题的 problem 对象。角色分布应兼顾热身、稳定输出、训练目标与上限。

输出：只返回一个完整 JSON 对象，符合 GENERATED-CONTEST.schema.json；不要 Markdown 代码围栏、说明文字或多个文件。用户可以直接将此 JSON 导入 OJ Insight，并选择保存为题单或比赛。建议 4–8 题，时长按题目数量和难度合理设置；目标完成比例是可调设计目标，不是保证 AC。
