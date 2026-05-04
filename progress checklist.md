# Progress Checklist

> 用途：根据 `HCI_RESEARCH_PIPELINE.md` 追踪当前 HCI 研究项目进度。建议每周更新一次状态、证据链接、风险和下一步。

## 项目概览

- 项目名称：Nasal Monitoring
- 当前阶段：待填写
- 目标 venue：待填写
- 当前版本日期：2026-05-04
- 总体状态：未开始 / 进行中 / 阻塞 / 已完成
- 本周最重要目标：
  - [ ] 待填写

## 状态标记

- `[ ]` 未开始
- `[~]` 进行中
- `[x]` 已完成
- `[!]` 阻塞或需要重构
- `[?]` 需要讨论或确认

## Pipeline 总进度

| 阶段 | 状态 | 完成证据 / 链接 | 负责人 | 截止日期 |
|---|---|---|---|---|
| Stage 1: Idea Pool | [ ] |  |  |  |
| Stage 2: Problem-GT Fit Check | [ ] |  |  |  |
| Stage 3: Field Understanding | [ ] |  |  |  |
| Stage 4: Research Question & Contribution Framing | [ ] |  |  |  |
| Stage 5: System Opportunity Definition | [ ] |  |  |  |
| Stage 6: Hardware / Software Co-Design | [ ] |  |  |  |
| Stage 7: Prototype Implementation | [ ] |  |  |  |
| Stage 8: Ground Truth Collection | [ ] |  |  |  |
| Stage 9: Evaluation Design | [ ] |  |  |  |
| Stage 10: Data Analysis | [ ] |  |  |  |
| Stage 11: Paper Framing | [ ] |  |  |  |
| Stage 12: Venue-Specific Rewriting | [ ] |  |  |  |

---

## Stage 1: Idea Pool

目标：广泛收集真实场景中的研究机会，不急着判断论文贡献。

- [ ] 写出 5-10 个候选 idea
- [ ] 每个 idea 都符合基本句式：真实场景、用户、任务、问题、系统方式、可量化改善
- [ ] 标注每个 idea 的用户群体和使用场景
- [ ] 标注每个 idea 可能使用的 sensing / device 能力
- [ ] 初步排除只依赖主观量表、无真实系统闭环或无可运行原型的方向

当前候选 idea：

| Idea | 真实用户 | 真实场景 | 核心问题 | 可能系统 | 备注 |
|---|---|---|---|---|---|
|  |  |  |  |  |  |

---

## Stage 2: Problem-GT Fit Check

目标：在正式投入前判断题目是否值得深入推进。

### 五项硬性筛选

- [ ] 真实问题存在：有明确用户、频率和失败后果
- [ ] Ground truth 存在：正确答案可定义，且比系统输出更可信
- [ ] 数据可采集：样本、隐私、伦理和采集成本可控
- [ ] 系统有必要：软硬件协同能带来实时感知、反馈、自动化或增强能力
- [ ] 评估可客观证明：有 baseline 和客观指标

### 快速评分

| 维度 | 分数 0-2 | 证据 | 风险 |
|---|---:|---|---|
| 真实问题 |  |  |  |
| Ground truth |  |  |  |
| 数据采集 |  |  |  |
| 系统必要性 |  |  |  |
| 客观评估 |  |  |  |
| 总分 |  |  |  |

判断：

- [ ] 8-10 分：值得深入推进
- [ ] 6-7 分：需要重构问题或缩小场景
- [ ] 0-5 分：暂不适合作为主线论文

---

## Stage 3: Field Understanding

目标：理解真实场景、当前 workflow、失败模式和系统介入点。

- [ ] 完成 3-5 位目标用户或专家访谈
- [ ] 完成实地观察或替代性的任务流程记录
- [ ] 画出当前 workflow
- [ ] 总结关键痛点和失败后果
- [ ] 明确可感知信号
- [ ] 明确 ground truth 来源
- [ ] 记录初步风险、隐私和伦理问题

Field study 记录：

| 对象 / 场景 | 方法 | 日期 | 关键发现 | 证据链接 |
|---|---|---|---|---|
|  |  |  |  |  |

---

## Stage 4: Research Question & Contribution Framing

目标：把 idea 变成清晰的论文问题和贡献。

- [ ] 写出 RQ1：真实场景中问题如何发生，用户需求和系统约束是什么
- [ ] 写出 RQ2：系统是否能准确、实时、稳定完成关键任务
- [ ] 写出 RQ3：系统是否改善真实或接近真实使用中的任务表现 / workflow
- [ ] 明确 2-3 个主贡献类型
- [ ] 避免把主贡献写成“用户感觉更好”“系统有潜力”“做了一个 app”

贡献草案：

- Empirical contribution：
- System contribution：
- Technical contribution：
- Evaluation contribution：
- Design implication：

---

## Stage 5: System Opportunity Definition

目标：定义系统到底要解决什么能力缺口。

- [ ] 明确现有 workflow 缺少的能力
- [ ] 说明为什么过去难以实现
- [ ] 说明系统通过什么软硬件协同机制实现
- [ ] 写出 sensing 目标
- [ ] 写出 interaction / feedback 目标
- [ ] 写出性能目标：延迟、准确率、能耗、鲁棒性
- [ ] 写出部署目标：设备、场景、使用时长、维护成本

系统目标：

| 目标 | 当前定义 | 目标值 / 约束 | 验证方式 |
|---|---|---|---|
| G1 感知目标 |  |  |  |
| G2 交互目标 |  |  |  |
| G3 性能目标 |  |  |  |
| G4 部署目标 |  |  |  |

---

## Stage 6: Hardware / Software Co-Design

目标：设计完整闭环，而不是单点算法或单个界面。

- [ ] 选择传感器 / 设备组合
- [ ] 验证信号是否匹配目标任务
- [ ] 分析环境、姿态、个体差异对信号的影响
- [ ] 决定本地推理、云端推理或端云协同
- [ ] 定义实时性需求和延迟上限
- [ ] 设计用户反馈、纠错和确认机制
- [ ] 评估电池、网络、佩戴舒适度、安装复杂度、隐私和成本约束

系统结构：

```text
Physical World
  -> Sensors / Devices
  -> Signal Processing
  -> Inference / Recognition / Estimation
  -> Interaction & Feedback
  -> User Action
  -> Logs / Ground Truth / Adaptation
```

---

## Stage 7: Prototype Implementation

目标：实现足以支撑论文 claim 的原型。

- [ ] 确定原型深度：Wizard-of-Oz / Offline / Interactive / Deployable / Longitudinal
- [ ] 实现数据采集模块
- [ ] 实现信号处理或特征提取模块
- [ ] 实现推理 / 判断 / 控制模块
- [ ] 实现用户反馈界面
- [ ] 实现日志记录模块
- [ ] 实现 ground truth 对齐机制
- [ ] 实现 baseline 对比能力

实现状态：

| 模块 | 状态 | 关键文件 / 设备 | 测试方式 | 备注 |
|---|---|---|---|---|
| 数据采集 | [ ] |  |  |  |
| 信号处理 | [ ] |  |  |  |
| 推理模块 | [ ] |  |  |  |
| 反馈界面 | [ ] |  |  |  |
| 日志记录 | [ ] |  |  |  |
| GT 对齐 | [ ] |  |  |  |
| Baseline | [ ] |  |  |  |

---

## Stage 8: Ground Truth Collection

目标：建立可信、独立、可复现的验证基础。

- [ ] 确定 ground truth 来源
- [ ] 确保 ground truth 独立于系统输出
- [ ] 写清标注规则
- [ ] 如有多人标注，计算一致性
- [ ] 对齐 ground truth 与传感器时间戳
- [ ] 记录采集环境
- [ ] 明确样本排除标准
- [ ] 处理隐私和伦理审批 / 知情同意

数据集记录：

| 项目 | 当前定义 |
|---|---|
| Participants / Objects / Environments |  |
| Sensors |  |
| Ground Truth 来源 |  |
| 标注规则 |  |
| Tasks / Events |  |
| Exclusion Criteria |  |
| Privacy / Ethics |  |

---

## Stage 9: Evaluation Design

目标：用匹配的实验回答 RQ，而不是堆指标。

- [ ] 设计 Technical Evaluation
- [ ] 设计 User / Task Evaluation
- [ ] 设计 Field / Deployment Evaluation
- [ ] 明确 baseline
- [ ] 明确 ablation study
- [ ] 明确 cross-user / cross-environment 测试
- [ ] 明确 failure case analysis
- [ ] 确定主要客观指标和补充主观指标

评估计划：

| Evaluation | 对应 RQ | 数据 | Baseline | Metrics | Protocol |
|---|---|---|---|---|---|
| E1 Technical |  |  |  |  |  |
| E2 User / Task |  |  |  |  |  |
| E3 Field / Deployment |  |  |  |  |  |

---

## Stage 10: Data Analysis

目标：把数据变成可信结论。

- [ ] 完成描述统计
- [ ] 计算置信区间或效应量
- [ ] 根据实验设计选择显著性检验 / mixed-effects model / repeated measures analysis
- [ ] 输出 confusion matrix / ROC / PR curve 等必要图表
- [ ] 完成 error analysis
- [ ] 总结系统在哪些条件下有效
- [ ] 总结系统在哪些用户、环境或任务下失败
- [ ] 完成定性主题、failure taxonomy、design implications 或 deployment lessons

关键结论草稿：

- 系统有效条件：
- 系统失败条件：
- 真实使用价值：
- 边界条件：

---

## Stage 11: Paper Framing

目标：把项目组织成一篇有清晰贡献的论文。

- [ ] 写出 title / abstract 草稿
- [ ] 写出 introduction 和 contribution list
- [ ] 完成 related work 结构
- [ ] 完成 formative study / problem understanding
- [ ] 完成 system design
- [ ] 完成 implementation
- [ ] 完成 evaluation protocol
- [ ] 完成 results
- [ ] 完成 discussion
- [ ] 完成 limitations
- [ ] 完成 conclusion

论文骨架状态：

| Section | 状态 | 当前问题 | 下一步 |
|---|---|---|---|
| Abstract | [ ] |  |  |
| Introduction | [ ] |  |  |
| Related Work | [ ] |  |  |
| Formative Study | [ ] |  |  |
| System Design | [ ] |  |  |
| Implementation | [ ] |  |  |
| Evaluation | [ ] |  |  |
| Results | [ ] |  |  |
| Discussion | [ ] |  |  |
| Limitations | [ ] |  |  |
| Conclusion | [ ] |  |  |

---

## Stage 12: Venue-Specific Rewriting

目标：根据目标 venue 调整学术身份和证据重点。

- [ ] 判断当前工作更像 CHI / IMWUT / MobiSys / MobiCom
- [ ] 明确目标 venue 最看重的证据
- [ ] 检查当前实验是否足以支撑该 venue
- [ ] 重写 abstract、introduction、contribution 和 discussion
- [ ] 对齐篇幅、格式、匿名要求和补充材料要求

Venue 判断：

| Venue | 当前匹配度 | 需要加强的证据 | 决策 |
|---|---|---|---|
| CHI |  | 人的问题、交互机制、用户行为、设计启示 |  |
| IMWUT / UbiComp |  | 真实场景、长期部署、上下文感知、鲁棒性 |  |
| MobiSys |  | 系统架构、移动 / 边缘约束、延迟、能耗、可靠性 |  |
| MobiCom |  | 通信链路、无线信号、协议、定位或网络改进 |  |

---

## 12 周推进节奏

| 周期 | 目标 | 状态 | 本周产物 | 风险 |
|---|---|---|---|---|
| Week 1: 选题筛选 | 5-10 个 idea；Problem-GT Fit Check；选出 1-2 个高分 idea | [ ] |  |  |
| Week 2: 场景理解 | 访谈 3-5 位用户 / 专家；观察 workflow；明确 GT 来源 | [ ] |  |  |
| Week 3: Pilot 数据 | 搭建最小采集装置；收集少量数据；验证信号和标注可行性 | [ ] |  |  |
| Week 4-6: 系统原型 | sensing pipeline；推理模块；反馈界面；日志与同步机制 | [ ] |  |  |
| Week 7-8: 技术评估 | 正式数据；模型训练 / 测试；baseline；ablation；失败案例 | [ ] |  |  |
| Week 9-10: 用户 / 任务评估 | 任务实验；客观任务指标；补充访谈；workflow 影响分析 | [ ] |  |  |
| Week 11-12: 写作 | Introduction；contribution；系统图；evaluation；venue 对齐 | [ ] |  |  |

---

## 一页式执行清单

### 1. Problem

- [ ] 真实用户是谁
- [ ] 真实场景是什么
- [ ] 高频任务是什么
- [ ] 当前失败或低效在哪里
- [ ] 失败后果是否客观存在

### 2. Ground Truth

- [ ] 正确答案是什么
- [ ] 谁或什么能提供正确答案
- [ ] ground truth 是否独立于系统
- [ ] ground truth 是否能和传感器数据时间同步
- [ ] 采集成本是否可控

### 3. System

- [ ] 为什么需要软硬件协同
- [ ] 使用哪些传感器或设备
- [ ] 系统输入是什么
- [ ] 系统输出是什么
- [ ] 用户如何接收反馈或纠错

### 4. Novelty

- [ ] 和已有方法相比新在哪里
- [ ] 是新场景、新 sensing、新系统机制、新交互还是新部署
- [ ] 是否避免了简单组合已有技术

### 5. Evaluation

- [ ] baseline 是什么
- [ ] 客观指标是什么
- [ ] 用户任务指标是什么
- [ ] 是否需要真实部署
- [ ] 失败案例如何分析

### 6. Contribution

- [ ] empirical contribution 是什么
- [ ] system contribution 是什么
- [ ] technical contribution 是什么
- [ ] design implication 是什么
- [ ] 最强的 2-3 个贡献是什么

### 7. Venue

- [ ] 更像 CHI、IMWUT、MobiSys 还是 MobiCom
- [ ] 目标 venue 最看重什么证据
- [ ] 当前实验是否足够支撑该 venue

---

## 风险与阻塞

| 日期 | 风险 / 阻塞 | 影响阶段 | 严重程度 | 解决方案 | 状态 |
|---|---|---|---|---|---|
|  |  |  |  |  |  |

## 决策记录

| 日期 | 决策 | 理由 | 替代方案 | 后续影响 |
|---|---|---|---|---|
|  |  |  |  |  |

## 每周更新记录

### Week 1

- 完成：
- 证据：
- 遇到的问题：
- 下周计划：

### Week 2

- 完成：
- 证据：
- 遇到的问题：
- 下周计划：
