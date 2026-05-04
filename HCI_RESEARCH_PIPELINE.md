# HCI 科研 Pipeline：真实问题导向的软硬件协同系统研究

---

## 0. 研究定位

### 适合的研究类型

你的理想研究形态可以概括为：

```text
真实场景中的真实问题
→ 可被感知、建模、干预或增强
→ 需要软硬件协同系统
→ 有客观 ground truth 或可验证结果
→ 能在真实用户或真实环境中评估
→ 形成系统贡献 + HCI / Ubicomp 洞察
```

### 不优先选择的研究类型

以下类型不是不能做，但不适合作为你的主线：

- 主要依赖主观量表作为核心结果的研究，例如“认知负载降低”“学习兴趣提升”。
- ground truth 很难获得或高度争议的研究，例如长期教育成效、抽象心理状态、复杂社会行为归因。
- 只做界面美化、交互包装，但没有真实系统能力提升的研究。
- 只做算法 benchmark，但没有真实用户、真实任务或真实部署语境的研究。
- 只做概念设计，没有可运行原型、数据闭环或实证验证的研究。

---

## 1. Pipeline 总览

```text
Idea Pool
  ↓
Problem-GT Fit Check
  ↓
Field Understanding
  ↓
Research Question & Contribution Framing
  ↓
System Opportunity Definition
  ↓
Hardware / Software Co-Design
  ↓
Prototype Implementation
  ↓
Ground Truth Collection
  ↓
Evaluation Design
  ↓
Data Analysis
  ↓
Paper Framing
  ↓
Venue-Specific Rewriting
```

每一步都有一个核心判断：

> 这一步是否让研究从“一个有趣 idea”更接近“一个可证明、可发表、可复用的知识贡献”？

---

## 2. Stage 1：Idea Pool

目标：先广泛收集研究机会，不急着判断论文贡献。

### 常见 idea 来源

- 日常生活中的高频低效行为。
- 专业工作流中的重复、危险、遗漏或延迟。
- 人体行为、物体状态、环境变化中可被感知的信号。
- 手机、可穿戴、IoT、雷达、摄像头、麦克风、IMU、压力、电容、Wi-Fi、BLE、RFID 等设备带来的新 sensing 能力。
- 现有系统中“能用但不好用”“能测但不准”“能识别但不能及时反馈”的缺口。
- 高风险或高成本任务中的辅助决策、提醒、监测、纠错。

### 一个合格 idea 的基本句式

```text
在 [真实场景] 中，
[某类用户] 经常需要完成 [真实任务]，
但由于 [感知不足 / 反馈滞后 / 操作复杂 / 环境限制 / 资源受限]，
导致 [客观可观察的问题]。
我们希望通过 [软硬件协同系统]，
实现 [可量化改善]。
```

示例：

```text
在居家康复场景中，
患者需要反复完成规定动作，
但由于缺少专业人员实时监督，
导致动作错误难以及时发现。
我们希望通过手机摄像头 + IMU + 反馈界面，
实现对动作质量的实时检测与纠正。
```

---

## 3. Stage 2：Problem-GT Fit Check

目标：在正式投入前，判断这个题目是否值得做。

这是整条 pipeline 中最重要的筛选环节。你的研究偏好决定了：没有可靠 ground truth 的问题，最好尽早淘汰或重构。

### 五个硬性筛选问题

1. **真实问题是否存在？**
   - 谁真的遇到了这个问题？
   - 发生频率高吗？
   - 不解决会带来什么实际损失？

2. **ground truth 是否真实存在？**
   - 是否能知道“正确答案”是什么？
   - 是否能用外部设备、人工标注、专家判断、系统记录或标准流程验证？
   - ground truth 是否比模型输出更可信？

3. **数据是否可采集？**
   - 是否能在合理时间内收集足够样本？
   - 是否涉及隐私、医疗、儿童、金融等高审批成本数据？
   - 是否能设计低风险、可控的采集流程？

4. **系统是否有必要？**
   - 这个问题是否真的需要软硬件协同？
   - 单纯做 App、问卷或模型是否无法解决？
   - 系统是否能产生实时感知、反馈、自动化或增强能力？

5. **评估是否能客观证明改进？**
   - 是否能比较准确率、延迟、错误率、完成时间、覆盖率、能耗、依从性、漏检率、误报率？
   - 是否存在合理 baseline？
   - 是否能在真实或接近真实场景中测试？

### 快速评分表

每项 0-2 分，总分 10 分。

| 维度 | 0 分 | 1 分 | 2 分 |
|---|---|---|---|
| 真实问题 | 想象出来的 | 有少量案例 | 高频且重要 |
| Ground truth | 不存在 | 可近似 | 清晰可靠 |
| 数据采集 | 很难 | 可控但成本高 | 可稳定采集 |
| 系统必要性 | 不需要系统 | 系统有帮助 | 非系统不可 |
| 客观评估 | 只能主观评价 | 有部分客观指标 | 多个强指标 |

建议：

- 8-10 分：值得深入推进。
- 6-7 分：需要重构问题或缩小场景。
- 0-5 分：暂时不适合作为主线论文。

---

## 4. Stage 3：Field Understanding

目标：理解真实场景，而不是直接开始造系统。

这一阶段回答：

```text
用户现在怎么做？
为什么这样做？
现有方法哪里失败？
系统介入会改变什么？
```

### 推荐方法

- 半结构化访谈。
- 实地观察。
- 任务流程拆解。
- 日志或历史记录分析。
- 专家咨询。
- 小规模 pilot 数据采集。
- 竞品或现有工具分析。

### 产出

这一阶段至少应该得到：

- 用户角色和使用场景。
- 当前 workflow。
- 关键痛点。
- 系统介入点。
- 可采集信号。
- 可定义 ground truth。
- 初步风险和伦理问题。

### Field Study 记录模板

```markdown
## 场景
- 地点：
- 用户：
- 任务：
- 频率：
- 失败后果：

## 当前流程
1. 
2. 
3. 

## 痛点
- 
- 

## 可感知信号
- 
- 

## Ground truth 来源
- 
- 

## 系统机会
- 
- 
```

---

## 5. Stage 4：Research Question & Contribution Framing

目标：把 idea 变成论文问题。

### 好的 RQ 结构

系统型 HCI 研究通常可以有三类 RQ：

```text
RQ1: 真实场景中，目标问题如何发生？有哪些用户需求和系统约束？
RQ2: 我们提出的软硬件协同系统能否准确、实时、稳定地完成关键任务？
RQ3: 在真实或接近真实使用中，该系统是否改善用户任务表现或工作流？
```

### 贡献类型

你的研究通常可以主打 2-3 类贡献：

1. **Problem / Empirical Contribution**
   - 揭示一个真实场景中的未充分解决问题。
   - 给出任务流程、失败模式、用户需求或设计空间。

2. **System Contribution**
   - 提出一个软硬件协同系统。
   - 包含 sensing、inference、feedback、interaction、deployment 的完整闭环。

3. **Technical Contribution**
   - 提出新的感知方法、校准方法、融合方法、低功耗机制、实时推理机制或鲁棒性设计。

4. **Evaluation Contribution**
   - 构建真实 ground truth 数据集。
   - 在真实环境中验证系统有效性。
   - 分析系统边界条件和失败案例。

5. **Design Implication**
   - 总结未来同类系统设计原则。
   - 说明用户如何接受、依赖、修正或绕开系统。

### 避免的贡献表述

不建议把主贡献写成：

- 用户“感觉更好”。
- 用户“可能更愿意使用”。
- 系统“具有潜力”。
- 原型“展示了可能性”。
- 量表显示“认知负载下降”。

更强的表述是：

- 系统将错误检测延迟从 A 降到 B。
- 系统在真实环境中达到 X% 准确率。
- 系统减少了 Y% 的漏检或误报。
- 用户完成任务时间降低了 Z%。
- 系统发现了人工流程中 N 类常见失败模式。

---

## 6. Stage 5：System Opportunity Definition

目标：定义系统到底要解决什么能力缺口。

一个系统型 HCI 论文不能只是“做一个工具”。它需要清楚说明系统机会：

```text
现有用户流程中缺少什么能力？
为什么这个能力以前难以实现？
你的系统通过什么软硬件协同机制实现它？
```

### 系统机会常见类型

- **感知缺口**：用户或现有系统无法实时知道某个状态。
- **反馈缺口**：错误发生后反馈太晚。
- **决策缺口**：用户无法在复杂信息中及时判断。
- **协作缺口**：多人或多设备之间状态不一致。
- **资源缺口**：移动端算力、电量、网络或传感器能力不足。
- **部署缺口**：实验室方法无法在真实环境中稳定运行。

### 系统目标模板

```markdown
## 系统目标

G1. 感知目标：
- 系统需要检测 / 识别 / 估计什么？

G2. 交互目标：
- 系统需要如何反馈给用户？
- 用户可以如何修正、确认或控制系统？

G3. 性能目标：
- 延迟：
- 准确率：
- 能耗：
- 鲁棒性：

G4. 部署目标：
- 设备：
- 场景：
- 使用时长：
- 维护成本：
```

---

## 7. Stage 6：Hardware / Software Co-Design

目标：设计一个完整闭环，而不是单点算法或单个界面。

### 推荐系统结构

```text
Physical World
  ↓
Sensors / Devices
  ↓
Signal Processing
  ↓
Inference / Recognition / Estimation
  ↓
Interaction & Feedback
  ↓
User Action
  ↓
Logs / Ground Truth / Adaptation
```

### 软硬件协同设计要点

1. **传感器选择**
   - 手机摄像头、麦克风、IMU、GPS。
   - 手表、耳机、眼镜、贴片、压力传感器。
   - Wi-Fi、BLE、RFID、UWB、毫米波雷达。
   - 环境传感器、智能家居、工业设备。

2. **信号与任务匹配**
   - 信号是否直接对应目标状态？
   - 是否容易受环境、姿态、个体差异影响？
   - 是否需要多模态融合？

3. **实时性**
   - 用户是否需要实时反馈？
   - 延迟上限是多少？
   - 本地推理还是云端推理？

4. **交互闭环**
   - 系统输出如何影响用户行为？
   - 用户是否能理解系统判断？
   - 用户是否能纠错或提供反馈？

5. **部署约束**
   - 电池。
   - 网络。
   - 佩戴舒适度。
   - 安装复杂度。
   - 隐私。
   - 成本。

### 系统创新来源

系统创新通常来自以下位置：

- 新的传感器组合。
- 新的放置方式或使用方式。
- 新的信号处理 pipeline。
- 新的多模态融合策略。
- 新的实时反馈机制。
- 新的端云协同架构。
- 新的低功耗或资源调度方法。
- 新的真实场景部署方法。

---

## 8. Stage 7：Prototype Implementation

目标：实现足够支撑论文 claim 的原型。

### 原型深度选择

| 原型类型 | 适用场景 | 风险 |
|---|---|---|
| Wizard-of-Oz | 验证交互概念 | 不能支撑系统性能 claim |
| Offline Prototype | 验证算法可行性 | 缺少真实使用闭环 |
| Interactive Prototype | 验证用户任务表现 | 部署和鲁棒性不足 |
| Deployable System | 支撑 IMWUT / MobiSys | 实现成本高 |
| Longitudinal Deployment | 支撑强真实世界贡献 | 时间和维护成本高 |

### 最小可发表系统

一个系统型 HCI 原型至少应该包含：

- 数据采集模块。
- 信号处理或特征提取模块。
- 推理 / 判断 / 控制模块。
- 用户反馈界面。
- 日志记录模块。
- ground truth 对齐机制。
- baseline 对比能力。

---

## 9. Stage 8：Ground Truth Collection

目标：建立可信的验证基础。

### Ground truth 的常见来源

| 类型 | 示例 | 可信度 | 成本 |
|---|---|---|---|
| 标准仪器 | 医疗仪器、运动捕捉、工业传感器 | 高 | 高 |
| 专家标注 | 医生、教练、技师、专业人员 | 高 | 中高 |
| 多人标注 | 视频、音频、行为片段 | 中高 | 中 |
| 系统记录 | 交易记录、设备日志、位置轨迹 | 中高 | 低中 |
| 物理事件 | 门开关、物体移动、按钮触发 | 高 | 低中 |
| 自报告 | diary、问卷、体验反馈 | 低中 | 低 |

你的主 ground truth 尽量选择前五类。自报告可以作为补充，但不应成为核心验证依据。

### Ground truth 设计原则

- ground truth 必须独立于你的系统输出。
- 标注规则要清晰，可复现。
- 多人标注需要计算一致性。
- 时间戳必须能和传感器数据对齐。
- 数据采集环境要记录清楚。
- 明确哪些样本被排除，以及为什么排除。

### 数据集记录模板

```markdown
## 数据集

### Participants / Objects / Environments
- 数量：
- 条件：
- 招募或采样方式：

### Sensors
- 设备：
- 采样率：
- 放置位置：
- 同步方式：

### Ground Truth
- 来源：
- 标注规则：
- 标注者：
- 一致性：

### Tasks / Events
- 类别：
- 次数：
- 时长：

### Exclusion Criteria
- 

### Privacy / Ethics
- 
```

---

## 10. Stage 9：Evaluation Design

目标：用匹配的实验回答 RQ，而不是堆指标。

### 推荐评估结构

系统型 HCI 研究通常可以设计三层评估：

```text
E1. Technical Evaluation
    系统是否准确、实时、稳定？

E2. User / Task Evaluation
    系统是否改善真实任务表现？

E3. Field / Deployment Evaluation
    系统是否能在真实环境中运行，并暴露有价值的边界条件？
```

### Technical Evaluation

常见指标：

- accuracy。
- precision / recall / F1。
- false positive rate。
- false negative rate。
- latency。
- throughput。
- energy consumption。
- robustness across users / environments / devices。
- calibration time。
- failure rate。

需要包含：

- baseline。
- ablation study。
- cross-user / cross-environment test。
- failure case analysis。

### User / Task Evaluation

优先选择客观任务指标：

- completion time。
- error rate。
- correction rate。
- number of missed events。
- number of unnecessary interventions。
- adherence / compliance。
- recovery time。
- task quality score from experts。
- workload distribution from logs。

主观指标可以保留为补充：

- usability。
- trust。
- perceived usefulness。
- comfort。
- privacy concern。

但主结论不要只依赖主观分数。

### Field / Deployment Evaluation

真实部署重点看：

- 系统在线时长。
- 数据丢失率。
- 用户实际使用频率。
- 用户绕开系统的情况。
- 环境变化造成的失败。
- 维护成本。
- 长期准确率漂移。
- 用户反馈如何改变系统设计。

---

## 11. Stage 10：Data Analysis

目标：把数据变成可信结论。

### 定量分析

根据问题选择：

- 描述统计。
- 置信区间。
- 效应量。
- 显著性检验。
- mixed-effects model。
- repeated measures analysis。
- error analysis。
- confusion matrix。
- ROC / PR curve。

关键不是“有没有显著性”，而是：

```text
系统在什么条件下有效？
对哪些用户有效？
在哪些环境下失效？
改进幅度是否足以支撑真实使用？
```

### 定性分析

定性材料用于解释系统表现：

- 用户为什么信任或不信任系统？
- 用户如何修正系统错误？
- 哪些反馈形式会打断任务？
- 系统失败是否可被用户容忍？
- 真实场景中出现了哪些设计时没想到的问题？

推荐输出：

- themes。
- failure taxonomy。
- design implications。
- deployment lessons。

---

## 12. Stage 11：Paper Framing

目标：把项目组织成一篇有清晰贡献的论文。

### 推荐论文骨架

```markdown
# Title

## Abstract
- Problem
- Gap
- System
- Evaluation
- Findings
- Contributions

## Introduction
- 真实问题
- 为什么重要
- 为什么现有方法不够
- 为什么需要软硬件协同
- 本文做了什么
- 贡献列表

## Related Work
- 应用场景相关工作
- sensing / system 相关工作
- HCI / Ubicomp 相关工作
- 和本文的差异

## Formative Study / Problem Understanding
- 场景
- 用户 / 专家
- 方法
- 发现
- 设计要求

## System Design
- 设计目标
- 系统架构
- 硬件
- 软件 pipeline
- 交互闭环

## Implementation
- 设备
- 模型 / 算法
- 数据同步
- 界面
- 部署细节

## Evaluation
- RQ
- 数据集
- ground truth
- baseline
- metrics
- protocol

## Results
- 技术性能
- 用户任务表现
- 部署表现
- failure cases

## Discussion
- 为什么有效
- 边界条件
- 对未来系统的启示
- 隐私、伦理、可部署性

## Limitations
- 样本
- 场景
- 设备
- ground truth
- 泛化性

## Conclusion
- 一句话总结贡献
```

### 强贡献写法

```text
We contribute:
1. An empirical characterization of ...
2. A deployable sensing-and-feedback system that ...
3. An evaluation with ... participants / ... hours / ... events showing ...
4. Design implications for future ...
```

### 弱贡献写法

避免：

```text
We built an app.
We explored the possibility of ...
Users liked the system.
The system has potential.
```

---

## 13. Stage 12：Venue-Specific Rewriting

目标：同一份研究工作可以转投，但要转换学术身份。

### CHI 写法

强调：

- 人的问题。
- 交互机制。
- 用户研究。
- 设计空间。
- 用户行为变化。
- 设计启示。

适合当论文核心是：

- 新交互范式。
- 人机协作方式。
- 用户如何理解、控制或信任系统。
- 系统改变了任务体验或工作流。

### IMWUT / UbiComp 写法

强调：

- 真实场景。
- 上下文感知。
- 长期部署。
- 传感器与用户行为。
- 普适性、鲁棒性、边界条件。

适合当论文核心是：

- sensing + interaction 的完整系统。
- in-the-wild 数据。
- 长期或半长期部署。
- 日常场景中的真实行为识别与反馈。

### MobiSys 写法

强调：

- 系统架构。
- 移动端 / 边缘端约束。
- 延迟、能耗、可靠性。
- 资源调度、端云协同、部署机制。

适合当论文核心是：

- 系统机制创新。
- 真实设备上的显著性能提升。
- 可复用平台或 runtime。

### MobiCom 写法

强调：

- 通信链路。
- 无线信号。
- 网络协议。
- 定位、传输、调度、吞吐、覆盖。

适合当论文核心是：

- 网络或无线通信本身的创新。
- 可证明的协议 / 链路 / 信道 / 定位改进。

---

## 14. 选题红绿灯

### 绿灯题目

优先推进：

- 有真实用户和高频场景。
- ground truth 清晰。
- 数据能在 1-3 个月内采集到初版。
- 系统需要软硬件协同。
- 能构造强 baseline。
- 有客观指标。
- 有部署可能。

### 黄灯题目

谨慎推进：

- 用户需求真实，但 ground truth 只能近似。
- 系统有趣，但真实问题不够强。
- 数据能采，但样本量可能不足。
- 主要指标客观，但需要一些主观补充。
- 技术可行性未知，需要 pilot。

### 红灯题目

尽量避开：

- 核心变量不可观察。
- 只能靠问卷证明。
- ground truth 依赖用户自我感受。
- 数据采集极难或审批成本极高。
- 只是把已有模型套到一个新场景。
- 没有真实 baseline。
- 系统失败也不会造成任何实际影响。

---

## 15. 常见高潜力应用方向

下面这些方向更容易满足“真实问题 + 客观 ground truth + 系统闭环”。

### 健康与康复

- 动作质量评估。
- 居家康复依从性。
- 跌倒、步态、姿态异常检测。
- 药物使用或护理流程提醒。

可用 ground truth：

- 专家评分。
- 视频标注。
- 医疗 / 康复设备。
- 动作捕捉。
- 事件记录。

### 工业与安全

- 工人动作风险识别。
- 设备操作错误检测。
- PPE 穿戴检测。
- 危险区域进入检测。
- 工具使用流程追踪。

可用 ground truth：

- 视频标注。
- 设备日志。
- 安全规范。
- 专家判断。
- 物理传感器。

### 日常生活与智能家居

- 老年人活动监测。
- 物品遗忘或误放检测。
- 家庭设备使用异常。
- 厨房安全。
- 室内定位和行为识别。

可用 ground truth：

- 门磁、开关、压力传感器。
- 摄像头标注。
- 设备日志。
- 物体标签。

### 运动与技能训练

- 姿态纠错。
- 动作节奏反馈。
- 工具使用技巧评估。
- 训练完成度识别。

可用 ground truth：

- 教练评分。
- IMU。
- 视频标注。
- 标准动作模板。

### 移动与可穿戴交互

- 无触摸交互。
- 情境感知提醒。
- 设备间协同。
- 低功耗持续 sensing。
- 可穿戴输入技术。

可用 ground truth：

- 任务事件。
- 系统日志。
- 人工标注。
- 控制实验标签。

---

## 16. 每周推进节奏

### Week 1：选题筛选

- 写 5-10 个 idea。
- 对每个 idea 做 Problem-GT Fit Check。
- 选出 1-2 个最高分 idea。

### Week 2：场景理解

- 访谈 3-5 位目标用户或专家。
- 观察现有流程。
- 画出 workflow。
- 明确 ground truth 来源。

### Week 3：Pilot 数据

- 搭建最小采集装置。
- 收集少量数据。
- 验证信号是否可用。
- 验证标注是否可行。

### Week 4-6：系统原型

- 实现 sensing pipeline。
- 实现推理模块。
- 实现反馈界面。
- 加入日志与同步机制。

### Week 7-8：技术评估

- 收集正式数据。
- 训练 / 测试模型。
- 做 baseline 和 ablation。
- 分析失败案例。

### Week 9-10：用户 / 任务评估

- 设计任务实验。
- 采集客观任务指标。
- 补充访谈。
- 分析系统对 workflow 的影响。

### Week 11-12：写作

- 写 introduction 和 contribution。
- 整理系统图。
- 写 evaluation。
- 对齐目标 venue。
- 迭代论文故事线。

---

## 17. 一页式执行清单

每次评估一个新主题时，按下面顺序回答。

```markdown
# HCI System Research Checklist

## 1. Problem
- 真实用户是谁？
- 真实场景是什么？
- 高频任务是什么？
- 当前失败或低效在哪里？
- 失败后果是否客观存在？

## 2. Ground Truth
- 正确答案是什么？
- 谁或什么能提供正确答案？
- ground truth 是否独立于我的系统？
- 是否能和传感器数据时间同步？
- 采集成本是否可控？

## 3. System
- 为什么需要软硬件协同？
- 使用哪些传感器或设备？
- 系统输入是什么？
- 系统输出是什么？
- 用户如何接收反馈或纠错？

## 4. Novelty
- 和已有方法相比，新在哪里？
- 是新场景、新 sensing、新系统机制、新交互，还是新部署？
- 是否只是简单组合已有技术？

## 5. Evaluation
- baseline 是什么？
- 客观指标是什么？
- 用户任务指标是什么？
- 是否需要真实部署？
- 失败案例如何分析？

## 6. Contribution
- empirical contribution 是什么？
- system contribution 是什么？
- technical contribution 是什么？
- design implication 是什么？
- 哪 2-3 个贡献最强？

## 7. Venue
- 更像 CHI、IMWUT、MobiSys 还是 MobiCom？
- 目标 venue 最看重什么证据？
- 当前实验是否足够支撑该 venue？
```

---