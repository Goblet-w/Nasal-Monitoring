# Progress Checklist

> 用途：根据 `HCI_RESEARCH_PIPELINE.md` 追踪当前 HCI 研究项目进度。建议每周更新一次状态、证据链接、风险和下一步。

## 项目概览

- 项目名称：Nasal Monitoring
- 当前阶段：Stage 6 Hardware / Software Co-Design + Stage 7 Pilot Prototype 进行中
- 目标 venue：待确认；当前更接近 IMWUT / UbiComp 或 MobiSys，若强化真实 workflow 和用户价值可转向 CHI
- 当前版本日期：2026-05-04
- 总体状态：进行中
- 本周最重要目标：
  - [~] 收敛手机声学鼻腔监测主线：优化 chirp / CSA 重建，明确鼻阻力 P-Q ground truth 方案，并规划鼻腔模型与真实测试验证

## 状态标记

- `[ ]` 未开始
- `[~]` 进行中
- `[x]` 已完成
- `[!]` 阻塞或需要重构
- `[?]` 需要讨论或确认

## Pipeline 总进度

| 阶段 | 状态 | 完成证据 / 链接 | 负责人 | 截止日期 |
|---|---|---|---|---|
| Stage 1: Idea Pool | [~] | 已形成两条方向：声学反射 / home acoustic rhinometry 主线，鼻呼吸模式识别为备选；见 `slides/20260303-Nasal breathing patterns.pdf`、`slides/20260310-Nasal Monitoring.pdf` |  |  |
| Stage 2: Problem-GT Fit Check | [~] | 已确认 R_nose、CSA、P-Q 曲线等客观 GT 来源；真实场景和采样方案仍需临床 / 用户验证 |  |  |
| Stage 3: Field Understanding | [~] | 已调研鼻内镜、喉镜、鼻阻力仪、声学鼻测量和相关 CFD / breathing pattern 文献；缺少专家访谈和真实 workflow 观察 |  |  |
| Stage 4: Research Question & Contribution Framing | [~] | 初步聚焦“低成本家庭鼻腔结构 / 阻力监测是否可行”；contribution 仍需根据 venue 精炼 |  |  |
| Stage 5: System Opportunity Definition | [~] | 初步定义手机扬声器 / 麦克风 chirp + 声学反射估计 CSA，并探索声学特征拟合 P-Q / 鼻阻力 |  |  |
| Stage 6: Hardware / Software Co-Design | [~] | 已比较 pressure sensor、microphone、smartphone、3D 打印鼻腔 / 管道模型；仍需确定最终硬件闭环 |  |  |
| Stage 7: Prototype Implementation | [~] | 已有管道距离测量 pilot，平均误差约 1.74 cm；CSA 重建和 P-Q 代理仍在优化 |  |  |
| Stage 8: Ground Truth Collection | [~] | 已识别鼻阻力仪、声学鼻测量、PQ 实验、3D 打印模型作为 GT；尚未正式采集真实鼻腔数据 |  |  |
| Stage 9: Evaluation Design | [~] | 技术评估雏形已形成：距离 / CSA / P-Q 曲线 / resistance proxy；用户或部署评估未定 |  |  |
| Stage 10: Data Analysis | [~] | 已对管道距离 pilot 做初步误差分析；尚无正式数据集统计分析 |  |  |
| Stage 11: Paper Framing | [ ] | 尚未形成完整论文骨架；slides 已包含 related work、motivation 和方法草稿素材 |  |  |
| Stage 12: Venue-Specific Rewriting | [?] | venue 身份待决策：IMWUT / MobiSys 更自然，CHI 需要更强 formative study 和真实 workflow 价值 |  |  |

---

## Stage 1: Idea Pool

目标：广泛收集真实场景中的研究机会，不急着判断论文贡献。

- [~] 写出 5-10 个候选 idea
- [x] 每个 idea 都符合基本句式：真实场景、用户、任务、问题、系统方式、可量化改善
- [x] 标注每个 idea 的用户群体和使用场景
- [x] 标注每个 idea 可能使用的 sensing / device 能力
- [x] 初步排除只依赖主观量表、无真实系统闭环或无可运行原型的方向

当前候选 idea：

| Idea | 真实用户 | 真实场景 | 核心问题 | 可能系统 | 备注 |
|---|---|---|---|---|---|
| 手机 / 低成本声学鼻腔监测 | 鼻塞、鼻炎、鼻中隔偏曲、术后随访用户；ENT 医生 | 家庭自测、术前 / 术后随访、鼻周期长期跟踪 | 医院鼻阻力仪 / 声学鼻测量昂贵且不连续，用户难以客观记录鼻腔阻塞变化 | 手机扬声器 / 麦克风播放 chirp，利用声学反射估计 CSA、长度和鼻阻力代理指标 | 当前主线；需要鼻腔模型和临床 GT 验证 |
| 鼻呼吸模式监测与疾病分类 | 有鼻部疾病或睡眠 / 呼吸问题的用户 | 日常呼吸、睡眠、运动或症状发作时段 | 鼻腔疾病可能改变呼吸节律、左右鼻腔分配和气流模式，但长期客观监测不足 | 压力传感器 + 麦克风采集 time-series airflow / sound，做模式识别 | 备选方向；自主神经调控导致模式解释和 GT 更复杂 |
| 3D 打印鼻腔 / 管道模型验证平台 | 研究者 | 实验室可控验证 | 真实鼻腔数据难以快速、低风险采集，算法需要已知结构和阻力作为 GT | CT / 简化几何模型 + 树脂 3D 打印 + 声学 / P-Q 实验 | 支撑主线的 validation infrastructure |

---

## Stage 2: Problem-GT Fit Check

目标：在正式投入前判断题目是否值得深入推进。

### 五项硬性筛选

- [~] 真实问题存在：有明确用户、频率和失败后果
- [x] Ground truth 存在：正确答案可定义，且比系统输出更可信
- [~] 数据可采集：样本、隐私、伦理和采集成本可控
- [x] 系统有必要：软硬件协同能带来实时感知、反馈、自动化或增强能力
- [~] 评估可客观证明：有 baseline 和客观指标

### 快速评分

| 维度 | 分数 0-2 | 证据 | 风险 |
|---|---:|---|---|
| 真实问题 | 1.5 | 鼻中隔偏曲、鼻塞、鼻周期和鼻阻力测量都有临床和日常监测价值；slides 已整理鼻内镜、鼻阻力仪、声学鼻测量和相关采购 / 仪器成本线索 | 仍缺少医生 / 用户访谈来证明高频场景和失败后果 |
| Ground truth | 2 | 可用鼻阻力仪、声学鼻测量、P-Q 实验、3D 打印模型已知 CSA / 长度作为独立 GT | 临床仪器接入和同步成本不确定 |
| 数据采集 | 1 | 管道 pilot 已可做；鼻腔模型可打印；真实鼻腔数据需要检查、伦理和知情同意 | 人体数据、隐私和医学场景审批可能拖慢进度 |
| 系统必要性 | 2 | 手机声学方案可把昂贵、低频、院内测试变成低成本家庭监测；软硬件协同必要 | 手机型号、姿态和环境噪声会影响鲁棒性 |
| 客观评估 | 1.5 | 可评估距离误差、CSA 重建误差、P-Q 曲线拟合、A/B resistance coefficients | baseline 和正式 protocol 未完全锁定 |
| 总分 | 8 | 值得继续推进，但需要尽快补专家 / 用户场景证据和真实 GT 可行性 | 若 GT 获取失败，主线需要退回 3D 模型 / bench evaluation |

判断：

- [x] 8-10 分：值得深入推进
- [ ] 6-7 分：需要重构问题或缩小场景
- [ ] 0-5 分：暂不适合作为主线论文

---

## Stage 3: Field Understanding

目标：理解真实场景、当前 workflow、失败模式和系统介入点。

- [ ] 完成 3-5 位目标用户或专家访谈
- [~] 完成实地观察或替代性的任务流程记录
- [~] 画出当前 workflow
- [~] 总结关键痛点和失败后果
- [x] 明确可感知信号
- [x] 明确 ground truth 来源
- [~] 记录初步风险、隐私和伦理问题

Field study 记录：

| 对象 / 场景 | 方法 | 日期 | 关键发现 | 证据链接 |
|---|---|---|---|---|
| 鼻腔 / 口腔 / 咽喉结构与现有检查 | 文献与 slides 调研 | 2026-02-24 | 已理解鼻内镜、喉镜、声带 / 软腭 / 会厌等结构关系；鼻中隔偏曲和鼻腔气流受结构影响 | `slides/20260224-Nasal, Oral, pharynx.pdf` |
| 鼻呼吸模式与疾病相关工作 | 文献与方案调研 | 2026-03-03 | 识别出 acoustic reflection 和 nasal breathing patterns 两条方向；呼吸模式受自主神经调控，解释难度较高 | `slides/20260303-Nasal breathing patterns.pdf` |
| 鼻阻力 / 声学鼻测量工作流 | 文献、仪器和 GT 调研 | 2026-03-10 | R_nose = Δp / Q 可作为核心客观指标；医院仪器昂贵，家庭监测存在机会 | `slides/20260310-Nasal Monitoring.pdf` |

---

## Stage 4: Research Question & Contribution Framing

目标：把 idea 变成清晰的论文问题和贡献。

- [~] 写出 RQ1：真实场景中问题如何发生，用户需求和系统约束是什么
- [~] 写出 RQ2：系统是否能准确、实时、稳定完成关键任务
- [~] 写出 RQ3：系统是否改善真实或接近真实使用中的任务表现 / workflow
- [~] 明确 2-3 个主贡献类型
- [~] 避免把主贡献写成“用户感觉更好”“系统有潜力”“做了一个 app”

贡献草案：

- Empirical contribution：刻画低成本声学鼻腔监测在鼻腔结构、鼻阻力和家庭自测场景中的可行性、限制和误差来源。
- System contribution：构建以手机扬声器 / 麦克风为核心的 home acoustic rhinometry 原型，结合可控鼻腔 / 管道模型和临床 GT。
- Technical contribution：基于 chirp、互相关 / 反卷积、声阻抗与反射系数进行 CSA / 长度重建，并探索声学特征拟合 P-Q 曲线和鼻阻力代理指标。
- Evaluation contribution：设计从简单管道、U-shaped tube、3D 打印鼻腔模型到真实鼻腔检查的逐级验证 protocol。
- Design implication：为家庭鼻腔阻塞监测、术后随访和低成本 ENT screening 提供系统设计启示。

---

## Stage 5: System Opportunity Definition

目标：定义系统到底要解决什么能力缺口。

- [x] 明确现有 workflow 缺少的能力
- [~] 说明为什么过去难以实现
- [~] 说明系统通过什么软硬件协同机制实现
- [x] 写出 sensing 目标
- [ ] 写出 interaction / feedback 目标
- [~] 写出性能目标：延迟、准确率、能耗、鲁棒性
- [~] 写出部署目标：设备、场景、使用时长、维护成本

系统目标：

| 目标 | 当前定义 | 目标值 / 约束 | 验证方式 |
|---|---|---|---|
| G1 感知目标 | 估计鼻腔 / 管道的距离、CSA 变化和鼻阻力相关代理指标 | 先在已知长度 / CSA 管道上稳定工作，再迁移到 3D 鼻腔模型和真实鼻腔 | 与物理长度、已知管径、声学鼻测量、鼻阻力仪、P-Q 实验对比 |
| G2 交互目标 | 面向家庭自测的简短声学测量流程和可解释反馈 | 目前未设计 UI；需定义用户如何放置手机、开始测量、确认左右鼻腔和查看结果 | Wizard-of-Oz 或低保真交互试验 |
| G3 性能目标 | 控制距离 / CSA / resistance proxy 的误差和鲁棒性 | 当前管道距离 pilot 平均误差约 1.74 cm；下一步需设定 CSA 与 P-Q 误差阈值 | 技术评估、cross-device / cross-environment 测试、失败案例分析 |
| G4 部署目标 | 尽量使用普通手机和低成本附加结构，减少临床设备依赖 | 家庭 / 门诊前后均可使用；成本和维护明显低于专业仪器 | 设备成本、测量时长、用户操作复杂度和数据质量评估 |

---

## Stage 6: Hardware / Software Co-Design

目标：设计完整闭环，而不是单点算法或单个界面。

- [x] 选择传感器 / 设备组合
- [~] 验证信号是否匹配目标任务
- [ ] 分析环境、姿态、个体差异对信号的影响
- [~] 决定本地推理、云端推理或端云协同
- [~] 定义实时性需求和延迟上限
- [ ] 设计用户反馈、纠错和确认机制
- [~] 评估电池、网络、佩戴舒适度、安装复杂度、隐私和成本约束

系统结构：

```text
Physical World
  -> Sensors / Devices: smartphone speaker / microphone, optional pressure sensor / flow meter, 3D printed tube or nasal model
  -> Signal Processing: chirp playback / recording, transfer function, cross-correlation, deconvolution, smoothing, peak detection
  -> Inference / Recognition / Estimation: distance, CSA reconstruction, acoustic resistance proxy, P-Q curve fitting
  -> Interaction & Feedback: not designed yet; next step is self-test protocol and result visualization
  -> User Action
  -> Logs / Ground Truth / Adaptation: known tube length / CSA, acoustic rhinometry, rhinomanometry, P-Q experiment
```

---

## Stage 7: Prototype Implementation

目标：实现足以支撑论文 claim 的原型。

- [x] 确定原型深度：Wizard-of-Oz / Offline / Interactive / Deployable / Longitudinal
- [~] 实现数据采集模块
- [~] 实现信号处理或特征提取模块
- [~] 实现推理 / 判断 / 控制模块
- [ ] 实现用户反馈界面
- [ ] 实现日志记录模块
- [~] 实现 ground truth 对齐机制
- [~] 实现 baseline 对比能力

实现状态：

| 模块 | 状态 | 关键文件 / 设备 | 测试方式 | 备注 |
|---|---|---|---|---|
| 数据采集 | [~] | 手机 / speaker / microphone；压力传感器与流量计为备选 GT 设备 | 简单管道、U-shaped tube、changing tube 录音 | 需标准化采样率、播放 / 录音同步和设备姿态 |
| 信号处理 | [~] | chirp signal、transfer function、cross-correlation、deconvolution、smoothing、peak detection | 管道距离和 CSA 反射实验 | 已观察到带宽影响互相关尖峰宽度 |
| 推理模块 | [~] | distance estimation、CSA reconstruction、half-power bandwidth / P-Q proxy | 与已知长度、管径、P-Q 曲线比较 | 当前距离平均误差约 1.74 cm；P-Q proxy 仍是设想 |
| 反馈界面 | [ ] |  |  |  |
| 日志记录 | [ ] |  |  |  |
| GT 对齐 | [~] | 已知管道长度 / 管径；鼻阻力仪；声学鼻测量；P-Q bench | 离线对齐 | 真实鼻腔 GT 尚未采集 |
| Baseline | [~] | clinical acoustic rhinometry、rhinomanometry、physical measurement | 对比 CSA / resistance / distance error | baseline access 未确定 |

---

## Stage 8: Ground Truth Collection

目标：建立可信、独立、可复现的验证基础。

- [x] 确定 ground truth 来源
- [x] 确保 ground truth 独立于系统输出
- [ ] 写清标注规则
- [ ] 如有多人标注，计算一致性
- [~] 对齐 ground truth 与传感器时间戳
- [~] 记录采集环境
- [ ] 明确样本排除标准
- [?] 处理隐私和伦理审批 / 知情同意

数据集记录：

| 项目 | 当前定义 |
|---|---|
| Participants / Objects / Environments | 当前优先对象是已知尺寸管道、U-shaped tube、changing tube、3D 打印鼻腔模型；真实 participants 需后续招募 |
| Sensors | 手机扬声器 / 麦克风；备选压力传感器、风压变送器、流量计 |
| Ground Truth 来源 | 已知管道长度 / 管径 / CSA、鼻阻力仪、声学鼻测量、P-Q 实验、临床检查报告 |
| 标注规则 | 管道实验可用物理尺寸直接标注；真实鼻腔需定义左右鼻腔、姿态、呼吸状态、症状和检查报告对齐规则 |
| Tasks / Events | chirp 测距、CSA reconstruction、P-Q curve measurement、单侧鼻腔 airflow / pressure measurement |
| Exclusion Criteria | 未定义；需考虑严重鼻腔异常、急性感染、无法稳定配合测量、录音质量差等 |
| Privacy / Ethics | 真实人体鼻腔数据、音频和医疗报告需要知情同意与数据脱敏；目前尚未完成审批 |

---

## Stage 9: Evaluation Design

目标：用匹配的实验回答 RQ，而不是堆指标。

- [~] 设计 Technical Evaluation
- [ ] 设计 User / Task Evaluation
- [ ] 设计 Field / Deployment Evaluation
- [~] 明确 baseline
- [~] 明确 ablation study
- [ ] 明确 cross-user / cross-environment 测试
- [~] 明确 failure case analysis
- [~] 确定主要客观指标和补充主观指标

评估计划：

| Evaluation | 对应 RQ | 数据 | Baseline | Metrics | Protocol |
|---|---|---|---|---|---|
| E1 Technical | RQ2 | 管道、U-shaped tube、changing tube、3D 鼻腔模型、真实鼻腔 GT | 已知尺寸、声学鼻测量、鼻阻力仪、P-Q bench | 距离误差、CSA error、P-Q fitting error、A/B coefficient error、failure rate | 逐级从简单管道到复杂鼻腔；比较不同 chirp 带宽、pulse duration、互相关 vs 反卷积 |
| E2 User / Task | RQ1 / RQ3 | 待招募用户或患者；低保真自测流程 | 临床检查或人工指导测量 | 测量完成率、操作时间、重试次数、结果理解度 | 尚未设计；需先完成专家 / 用户访谈 |
| E3 Field / Deployment | RQ3 | 家庭短期或门诊前后测量 | 医院鼻阻力 / 声学鼻测量结果 | longitudinal trend consistency、symptom correlation、device robustness | 后续阶段；当前证据不足 |

---

## Stage 10: Data Analysis

目标：把数据变成可信结论。

- [~] 完成描述统计
- [ ] 计算置信区间或效应量
- [ ] 根据实验设计选择显著性检验 / mixed-effects model / repeated measures analysis
- [ ] 输出 confusion matrix / ROC / PR curve 等必要图表
- [~] 完成 error analysis
- [~] 总结系统在哪些条件下有效
- [~] 总结系统在哪些用户、环境或任务下失败
- [ ] 完成定性主题、failure taxonomy、design implications 或 deployment lessons

关键结论草稿：

- 系统有效条件：在已知简单管道上，chirp + transfer function / peak detection 可以估计距离；当前平均误差约 1.74 cm。
- 系统失败条件：峰值未识别、扬声器到套件口的固定偏移、播放 / 录音线程不同步、管道结构复杂、反射峰重叠、手机频响差异。
- 真实使用价值：潜在价值在于把鼻阻力 / 鼻腔结构监测从院内专业仪器扩展到低成本家庭自测和随访。
- 边界条件：真实鼻腔是双出口、复杂腔体、非刚性组织，和简单 airway / straight tube 假设不同；需要鼻腔模型与临床 GT 验证。

---

## Stage 11: Paper Framing

目标：把项目组织成一篇有清晰贡献的论文。

- [ ] 写出 title / abstract 草稿
- [ ] 写出 introduction 和 contribution list
- [~] 完成 related work 结构
- [~] 完成 formative study / problem understanding
- [~] 完成 system design
- [~] 完成 implementation
- [~] 完成 evaluation protocol
- [ ] 完成 results
- [ ] 完成 discussion
- [ ] 完成 limitations
- [ ] 完成 conclusion

论文骨架状态：

| Section | 状态 | 当前问题 | 下一步 |
|---|---|---|---|
| Abstract | [ ] | 论文身份未定 | 等 venue 和主贡献稳定后再写 |
| Introduction | [ ] | motivation 仍需从“技术可行”提升到“真实场景必要” | 补专家 / 用户证据和医院 workflow |
| Related Work | [~] | 已有鼻腔结构、鼻阻力、声学鼻测量、呼吸模式、ear canal acoustic reconstruction 等材料 | 整理成 3-4 个 related work cluster |
| Formative Study | [~] | 目前主要是文献和仪器调研，缺少访谈 | 访谈 ENT 医生 / 患者或补替代性 workflow study |
| System Design | [~] | 核心 sensing pipeline 有雏形，交互与部署目标不足 | 画系统图并定义自测流程 |
| Implementation | [~] | pilot 算法和管道实验已有，代码 / 原型归档待整理 | 固化数据采集和处理 pipeline |
| Evaluation | [~] | 技术评估路线已明确，用户 / deployment 评估不足 | 写出正式 protocol 和 baseline |
| Results | [ ] | 只有 pilot 结果 | 完成正式实验后补 |
| Discussion | [ ] | 缺真实场景 evidence | 后续写 limitations 和 deployment lessons |
| Limitations | [ ] | 可预见但未系统整理 | 从 GT、手机差异、鼻腔复杂结构、伦理角度整理 |
| Conclusion | [ ] | 尚早 | 末期完成 |

---

## Stage 12: Venue-Specific Rewriting

目标：根据目标 venue 调整学术身份和证据重点。

- [~] 判断当前工作更像 CHI / IMWUT / MobiSys / MobiCom
- [~] 明确目标 venue 最看重的证据
- [?] 检查当前实验是否足以支撑该 venue
- [ ] 重写 abstract、introduction、contribution 和 discussion
- [ ] 对齐篇幅、格式、匿名要求和补充材料要求

Venue 判断：

| Venue | 当前匹配度 | 需要加强的证据 | 决策 |
|---|---|---|---|
| CHI | 中 | 人的问题、交互机制、用户行为、设计启示 | 只有在补强 ENT workflow、患者自测痛点和交互反馈后才适合 |
| IMWUT / UbiComp | 中高 | 真实场景、长期部署、上下文感知、鲁棒性 | 若能做家庭 / 门诊前后 longitudinal monitoring，这是最自然方向之一 |
| MobiSys | 中高 | 系统架构、移动 / 边缘约束、延迟、能耗、可靠性 | 若技术核心是手机声学 sensing pipeline、鲁棒性和部署约束，可重点考虑 |
| MobiCom | 低 | 通信链路、无线信号、协议、定位或网络改进 | 当前不以通信 / 网络机制为核心，暂不优先 |

---

## 12 周推进节奏

| 周期 | 目标 | 状态 | 本周产物 | 风险 |
|---|---|---|---|---|
| Week 1: 选题筛选 | 5-10 个 idea；Problem-GT Fit Check；选出 1-2 个高分 idea | [~] | 鼻腔结构、现有检测、鼻中隔偏曲和 CFD 文献梳理；主线收敛到 acoustic reflection / nasal monitoring | 候选 idea 数量不多，但主线已经较清晰 |
| Week 2: 场景理解 | 访谈 3-5 位用户 / 专家；观察 workflow；明确 GT 来源 | [~] | 调研鼻呼吸模式、压力传感器 + 麦克风、3D 鼻腔打印、声学反射方向 | 缺少真实医生 / 患者访谈 |
| Week 3: Pilot 数据 | 搭建最小采集装置；收集少量数据；验证信号和标注可行性 | [x] | 明确 R_nose、声学鼻测量、home acoustic rhinometry；初步定义 GT 与 motivation | 真实鼻腔数据采集仍不确定 |
| Week 4-6: 系统原型 | sensing pipeline；推理模块；反馈界面；日志与同步机制 | [~] | CSA rationale、chirp / 互相关 / 反卷积、管道距离 pilot、P-Q / resistance 方案 | 交互界面、日志、真实鼻腔验证尚未完成 |
| Week 7-8: 技术评估 | 正式数据；模型训练 / 测试；baseline；ablation；失败案例 | [ ] |  |  |
| Week 9-10: 用户 / 任务评估 | 任务实验；客观任务指标；补充访谈；workflow 影响分析 | [ ] |  |  |
| Week 11-12: 写作 | Introduction；contribution；系统图；evaluation；venue 对齐 | [ ] |  |  |

---

## 一页式执行清单

### 1. Problem

- [~] 真实用户是谁
- [~] 真实场景是什么
- [~] 高频任务是什么
- [x] 当前失败或低效在哪里
- [~] 失败后果是否客观存在

### 2. Ground Truth

- [x] 正确答案是什么
- [x] 谁或什么能提供正确答案
- [x] ground truth 是否独立于系统
- [~] ground truth 是否能和传感器数据时间同步
- [~] 采集成本是否可控

### 3. System

- [x] 为什么需要软硬件协同
- [x] 使用哪些传感器或设备
- [x] 系统输入是什么
- [~] 系统输出是什么
- [ ] 用户如何接收反馈或纠错

### 4. Novelty

- [~] 和已有方法相比新在哪里
- [~] 是新场景、新 sensing、新系统机制、新交互还是新部署
- [?] 是否避免了简单组合已有技术

### 5. Evaluation

- [~] baseline 是什么
- [~] 客观指标是什么
- [ ] 用户任务指标是什么
- [?] 是否需要真实部署
- [~] 失败案例如何分析

### 6. Contribution

- [~] empirical contribution 是什么
- [~] system contribution 是什么
- [~] technical contribution 是什么
- [ ] design implication 是什么
- [~] 最强的 2-3 个贡献是什么

### 7. Venue

- [~] 更像 CHI、IMWUT、MobiSys 还是 MobiCom
- [~] 目标 venue 最看重什么证据
- [?] 当前实验是否足够支撑该 venue

---

## 风险与阻塞

| 日期 | 风险 / 阻塞 | 影响阶段 | 严重程度 | 解决方案 | 状态 |
|---|---|---|---|---|---|
| 2026-05-04 | 缺少医生 / 用户访谈，真实痛点和 workflow 证据不足 | Stage 3, Stage 4, Stage 11, Stage 12 | 高 | 尽快访谈 ENT 医生、患者或做替代性 workflow study，确认家庭监测任务频率和失败后果 | [~] |
| 2026-05-04 | 真实鼻腔 ground truth 获取难度高，包括鼻阻力仪、声学鼻测量、P-Q 同步和伦理审批 | Stage 8, Stage 9 | 高 | 先用已知管道和 3D 打印鼻腔模型完成技术验证，再推进临床 GT 合作 | [~] |
| 2026-05-04 | 简单管道 / airway 假设和真实鼻腔双出口、复杂腔体不一致 | Stage 6, Stage 7, Stage 10 | 中高 | 使用 U-shaped tube、changing tube 和 3D 鼻腔模型逐级增加复杂度，单独分析反射峰重叠和误差来源 | [~] |
| 2026-05-04 | 手机声学信号受设备频响、姿态、环境噪声和播放 / 录音同步影响 | Stage 6, Stage 7, Stage 9 | 中 | 做 cross-device / cross-environment ablation，加入校准信号、固定夹具或标准化测量流程 | [~] |
| 2026-05-04 | 论文身份仍不稳定：HCI 场景贡献、IMWUT 部署贡献、MobiSys 系统贡献需要不同证据 | Stage 4, Stage 11, Stage 12 | 中 | 暂按 IMWUT / MobiSys 双路线准备证据，同时补场景访谈以保留 CHI 可能性 | [?] |

## 决策记录

| 日期 | 决策 | 理由 | 替代方案 | 后续影响 |
|---|---|---|---|---|
| 2026-03-03 | 将 acoustic reflection 和 nasal breathing patterns 作为两条候选方向 | 两者都能利用低成本传感器，但 acoustic reflection 更容易定义结构性 GT | 只做呼吸模式识别 | 后续主线逐步转向声学反射和 CSA |
| 2026-03-10 | 把 R_nose、CSA 和 home acoustic rhinometry 作为主线核心指标 | R_nose = Δp / Q 有清晰医学含义，声学鼻测量提供可对比 baseline | 继续只做时间序列呼吸模式 | 研究从“模式识别”转向“结构 / 阻力客观估计” |
| 2026-03-24 | 用声阻抗、反射系数和 inverse scattering 解释 CSA reconstruction | 能把 chirp 反射信号和截面积变化建立理论联系 | 仅做经验特征分类 | 增强 technical contribution，但需要更严谨的实验验证 |
| 2026-03-31 | 增加 P-Q 曲线、Rohrer equation 和 resistance coefficients A/B 作为阻力解释路线 | CSA 只能描述几何，P-Q / resistance 能更直接连接鼻阻塞功能 | 只报告 CSA 和距离误差 | evaluation 需要新增压力 / 流量 GT 或临床鼻阻力仪数据 |

## 每周更新记录

### Week 1

- 完成：鼻腔、口腔、咽喉结构梳理；鼻内镜、喉镜和鼻中隔偏曲相关检测 / CFD 文献调研。
- 证据：`slides/20260224-Nasal, Oral, pharynx.pdf`
- 遇到的问题：研究问题还比较宽，尚未明确系统介入点和可量化指标。
- 下周计划：比较 acoustic reflection 和 nasal breathing patterns 两条方向，寻找 GT 和低成本硬件入口。

### Week 2

- 完成：调研鼻呼吸模式相关论文，提出 pressure sensor + microphone 初步测试和 3D 鼻腔打印想法。
- 证据：`slides/20260303-Nasal breathing patterns.pdf`
- 遇到的问题：呼吸模式受自主神经系统影响，疾病分类的 GT 和因果解释较复杂。
- 下周计划：收敛到更可客观验证的 R_nose、CSA 和声学鼻测量方向。

### Week 3

- 完成：明确 R_nose = Δp / Q、声学鼻测量、home acoustic rhinometry 和鼻阻力仪作为主线指标 / baseline。
- 证据：`slides/20260310-Nasal Monitoring.pdf`
- 遇到的问题：需要把“低成本家庭监测”的 motivation 和临床工作流讲得更清楚。
- 下周计划：设计 CSA reconstruction experiment 和鼻腔模型测试路径。

### Week 4

- 完成：规划 CSA reconstruction、鼻腔 testing、购买 / 打印鼻腔模型、鼻内镜 / 鼻阻力 / 声学鼻测量报告和手机声学反射算法验证。
- 证据：`slides/20260317-CSA.pdf`
- 遇到的问题：鼻腔结构是双出口复杂腔体，不能直接套用单出口 airway 的简单假设。
- 下周计划：补清楚 CSA measurement rationale 和反射系数 / 截面积关系。

### Week 5

- 完成：建立声阻抗、反射系数、CSA 反推、chirp 互相关和反卷积的理论说明；比较不同 chirp 带宽。
- 证据：`slides/20260324-CSA rationale.pdf`
- 遇到的问题：需要优化 CSA reconstruction，处理反射峰宽度、噪声敏感和复杂管道多反射。
- 下周计划：做距离测量和 P-Q / tube resistance 方案，连接结构指标和功能性鼻阻力。

### Week 6

- 完成：完成 tube distance measurement pilot，平均误差约 1.74 cm；整理 Poiseuille / Darcy-Weisbach / Rohrer equation、P-Q 实验和 acoustic resistance proxy 思路。
- 证据：`slides/20260331-chirp signal, CSA, resistance.pdf`
- 遇到的问题：部分峰值未识别；固定偏移可能来自扬声器到套件口长度；P-Q 和 A/B 系数的 motivation 还需更清楚。
- 下周计划：优化 chirp / peak detection / CSA reconstruction；确定鼻腔模型实验和真实 GT 采集方案。
