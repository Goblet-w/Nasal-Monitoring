# Progress Checklist

> 用途：根据 `HCI_RESEARCH_PIPELINE.md` 追踪当前 HCI 研究项目进度。建议每周更新一次状态、证据链接、风险和下一步。

## 项目概览

- 项目名称：Nasal Monitoring
- 当前阶段：Stage 3 Field Understanding 已取得临床合作入口；Stage 6/7 硬件原型（PQ Module / nosense Module）已搭建并烧录，进入 P-Q 标定与声学→A/B 系数建模
- 目标 venue：待确认；当前更接近 IMWUT / UbiComp 或 MobiSys，若强化真实 workflow 和用户价值可转向 CHI
- 当前版本日期：2026-09-13
- 总体状态：进行中
- 本周最重要目标：
  - [~] 完成 PQ Module 标定；推进声学特征 → A/B 系数建模（B 线性回归、A 训练模型）；准备医院 GT 分时采集 protocol

## 状态标记

- `[ ]` 未开始
- `[~]` 进行中
- `[x]` 已完成
- `[!]` 阻塞或需要重构
- `[?]` 需要讨论或确认

## Pipeline 总进度

| 阶段 | 状态 | 完成证据 / 链接 | 负责人 | 截止日期 |
|---|---|---|---|---|
| Stage 1: Idea Pool | [x] | 已完成方向筛选，主线确定为居家声学鼻阻力 / P-Q 曲线建模；CSA 降级为生理结构先验和辅助分析 |  |  |
| Stage 2: Problem-GT Fit Check | [x] | 已确认 P-Q 曲线、鼻阻力仪、临床单侧鼻腔阻力测试可作为客观 GT；深圳大学总医院合作可在伦理后支持设备使用和用户招募 |  |  |
| Stage 3: Field Understanding | [~] | 已完成医院合作沟通、本人鼻阻力测试体验和临床用途梳理；当前必须补 motivation literature review，确认居家多时间点鼻阻力监测的用户与场景，避免后续白做 |  |  |
| Stage 4: Research Question & Contribution Framing | [~] | RQ 初步聚焦“能否用居家声学 AC 信号推断鼻腔气流/压力相关 DC 信息，并恢复动态鼻阻力趋势” |  |  |
| Stage 5: System Opportunity Definition | [~] | 系统机会从“重建鼻腔几何”调整为“补充门诊单次鼻阻力测量无法覆盖的多时间点阻力趋势” |  |  |
| Stage 6: Hardware / Software Co-Design | [~] | 设备组合聚焦声学发射-接收 + 鼻阻力 GT；深度学习用于从声学特征估计 P-Q 曲线 / 动态阻力曲线 |  |  |
| Stage 7: Prototype Implementation | [~] | 既有 chirp / 管道 pilot 可转为阻力代理特征验证；下一步优先设计 P-Q GT 同步采集，而不是优化 CSA reconstruction |  |  |
| Stage 8: Ground Truth Collection | [~] | 医院合作入口已建立；伦理审核后可使用鼻阻力 GT 设备并招募用户；当前已有真实临床测量流程体验 |  |  |
| Stage 9: Evaluation Design | [~] | 评估指标改为 P-Q curve error、dynamic nasal resistance trend error、用药/堵塞状态区分能力；CSA 误差降为可选分析 |  |  |
| Stage 10: Data Analysis | [~] | 已对管道距离 pilot 做初步误差分析；尚无正式数据集统计分析 |  |  |
| Stage 11: Paper Framing | [ ] | 尚未形成完整论文骨架；slides 已包含 related work、motivation 和方法草稿素材 |  |  |
| Stage 12: Venue-Specific Rewriting | [?] | venue 身份待决策：IMWUT / MobiSys 更自然，CHI 需要更强 formative study 和真实 workflow 价值 |  |  |

---

## Stage 1: Idea Pool

目标：广泛收集真实场景中的研究机会，不急着判断论文贡献。

- [x] 完成候选方向筛选并确定当前主线
- [x] 每个 idea 都符合基本句式：真实场景、用户、任务、问题、系统方式、可量化改善
- [x] 标注每个 idea 的用户群体和使用场景
- [x] 标注每个 idea 可能使用的 sensing / device 能力
- [x] 初步排除只依赖主观量表、无真实系统闭环或无可运行原型的方向

当前候选 idea：

| Idea | 真实用户 | 真实场景 | 核心问题 | 可能系统 | 备注 |
|---|---|---|---|---|---|
| 居家声学鼻阻力 / P-Q 曲线监测 | 反复鼻塞、鼻炎、鼻中隔偏曲、鼻甲肥大、术前术后随访患者；ENT 医生 | 家庭多时间点自测、症状发作时测量、用药前后对比、术前术后随访 | 门诊鼻阻力仪只能提供单次快照，但鼻腔堵塞状态随时间变化；患者真正堵塞时医生缺少客观 P-Q / 阻力数据 | 声学发射-接收 + 深度学习，从声学 AC 信号估计 P-Q 曲线和动态鼻阻力趋势 | 当前主线；不优先承诺 CSA 精确重建 |
| 手机 / 低成本声学鼻腔结构监测 | 鼻塞、鼻炎、鼻中隔偏曲、术后随访用户；ENT 医生 | 家庭自测、术前 / 术后随访、鼻周期长期跟踪 | 医院鼻阻力仪 / 声学鼻测量昂贵且不连续，用户难以客观记录鼻腔阻塞变化 | 手机扬声器 / 麦克风播放 chirp，利用声学反射估计 CSA、长度和鼻阻力代理指标 | 降级为辅助方向；CSA 实现苛刻，先作为结构洞察和特征来源 |
| 鼻呼吸模式监测与疾病分类 | 有鼻部疾病或睡眠 / 呼吸问题的用户 | 日常呼吸、睡眠、运动或症状发作时段 | 鼻腔疾病可能改变呼吸节律、左右鼻腔分配和气流模式，但长期客观监测不足 | 压力传感器 + 麦克风采集 time-series airflow / sound，做模式识别 | 备选方向；自主神经调控导致模式解释和 GT 更复杂 |
| 3D 打印鼻腔 / 管道模型验证平台 | 研究者 | 实验室可控验证 | 真实鼻腔数据难以快速、低风险采集，算法需要已知结构和阻力作为 GT | CT / 简化几何模型 + 树脂 3D 打印 + 声学 / P-Q 实验 | 支撑主线的 validation infrastructure |

---

## Stage 2: Problem-GT Fit Check

目标：在正式投入前判断题目是否值得深入推进。

### 五项硬性筛选

- [x] 真实问题存在：有明确用户、频率和失败后果
- [x] Ground truth 存在：正确答案可定义，且比系统输出更可信
- [x] 数据可采集：样本、隐私、伦理和采集成本可控
- [x] 系统有必要：软硬件协同能带来实时感知、反馈、自动化或增强能力
- [x] 评估可客观证明：有 baseline 和客观指标

### 快速评分

| 维度 | 分数 0-2 | 证据 | 风险 |
|---|---:|---|---|
| 真实问题 | 2 | 深圳大学总医院唐志元副主任确认鼻阻力和声反射是有临床意义的辅助评估手段；不同时间鼻腔状态不同，居家多时间点量化堵塞状态有价值 | 仍需把目标人群进一步收窄到鼻炎 / 鼻阻塞治疗管理或术前术后随访 |
| Ground truth | 2 | 医院鼻阻力测试可输出单侧鼻腔 P-Q 曲线；伦理审核后有机会使用 GT 设备并招募用户 | 需要伦理审批、设备排期和临床流程配合 |
| 数据采集 | 1.5 | 已完成本人临床鼻阻力测试体验，明确单侧鼻孔封闭、口鼻模具、闭口呼吸、多轮正常呼吸和 P-Q 曲线显示流程 | 人体数据、隐私和医学场景审批仍会影响时间线 |
| 系统必要性 | 2 | 声学方案目标是把门诊单次测量扩展成居家快速多次测量，捕捉症状发作、用药前后、早晚波动和鼻周期状态 | 手机型号、姿态、环境噪声和鼻腔声学耦合会影响鲁棒性 |
| 客观评估 | 2 | 可直接比较声学模型估计的 P-Q 曲线、动态鼻阻力曲线和鼻阻力仪 GT；也可评估用药前后、堵塞/通畅状态区分 | baseline protocol 需要和医院共同细化 |
| 总分 | 9.5 | 值得继续推进；motivation 已从技术可行性转向明确临床工作流缺口 | 主要风险从“motivation 不足”转为“临床 GT 采集和算法泛化” |

判断：

- [x] 8-10 分：值得深入推进
- [ ] 6-7 分：需要重构问题或缩小场景
- [ ] 0-5 分：暂不适合作为主线论文

---

## Stage 3: Field Understanding

目标：理解真实场景、当前 workflow、失败模式和系统介入点。

- [~] 完成 3-5 位目标用户或专家访谈
- [~] 完成 motivation literature review：鼻阻塞时间变化 / 鼻周期、鼻阻力临床用途、鼻炎或慢性鼻塞治疗管理、术前术后客观评估
- [x] 完成实地观察或替代性的任务流程记录
- [x] 画出当前 workflow
- [x] 总结关键痛点和失败后果
- [x] 明确可感知信号
- [x] 明确 ground truth 来源
- [x] 记录初步风险、隐私和伦理问题

Field study 记录：

| 对象 / 场景 | 方法 | 日期 | 关键发现 | 证据链接 |
|---|---|---|---|---|
| 鼻腔 / 口腔 / 咽喉结构与现有检查 | 文献与 slides 调研 | 2026-02-24 | 已理解鼻内镜、喉镜、声带 / 软腭 / 会厌等结构关系；鼻中隔偏曲和鼻腔气流受结构影响 | `slides/20260224-Nasal, Oral, pharynx.pdf` |
| 鼻呼吸模式与疾病相关工作 | 文献与方案调研 | 2026-03-03 | 识别出 acoustic reflection 和 nasal breathing patterns 两条方向；呼吸模式受自主神经调控，解释难度较高 | `slides/20260303-Nasal breathing patterns.pdf` |
| 鼻阻力 / 声学鼻测量工作流 | 文献、仪器和 GT 调研 | 2026-03-10 | R_nose = Δp / Q 可作为核心客观指标；医院仪器昂贵，家庭监测存在机会 | `slides/20260310-Nasal Monitoring.pdf` |
| 深圳大学总医院 ENT 合作 | 医生沟通 | 2026-06-02 | 唐志元副主任支持医工结合，认为不同时间鼻腔堵塞状态不同；若能居家监测，在堵塞发生时提供更多量化数据有意义；伦理审核后可合作 GT 设备和用户招募 | 外部合作记录 |
| 本人鼻阻力临床测量体验 | 真实测试体验 | 2026-06-02 | 单侧鼻孔用胶带封闭，口鼻覆盖硅胶状模具，闭口后用另一侧鼻孔多轮正常呼吸；电脑显示呼吸过程中的单鼻孔 P-Q 曲线，用于表征阻力 | 外部合作记录 |
| Motivation literature review | 系统性文献调研 | 待完成 | 需要用文献确认：谁需要居家多时间点鼻阻力监测、鼻阻塞是否有足够时间变化、P-Q / 鼻阻力是否能支持治疗或术后决策、主观鼻塞和客观阻力是否存在偏差 | 待补充 |

---

## Stage 4: Research Question & Contribution Framing

目标：把 idea 变成清晰的论文问题和贡献。

- [~] 写出 RQ1：真实场景中问题如何发生，用户需求和系统约束是什么
- [~] 写出 RQ2：系统是否能准确、实时、稳定完成关键任务
- [~] 写出 RQ3：系统是否改善真实或接近真实使用中的任务表现 / workflow
- [~] 明确 2-3 个主贡献类型
- [~] 避免把主贡献写成“用户感觉更好”“系统有潜力”“做了一个 app”

贡献草案：

- Empirical contribution：刻画鼻阻塞患者在多时间点、症状发作、用药前后和术前术后随访中缺少客观动态鼻阻力数据的临床工作流缺口。
- System contribution：构建以声学发射-接收为核心的居家鼻阻力监测原型，用声学信号估计 P-Q 曲线和动态鼻阻力趋势，并对接医院鼻阻力仪 GT。
- Technical contribution：探索从声学 AC 信号推断气流/压力相关 DC 生理信息的模型，包括声学特征、鼻腔生理结构先验和深度学习 P-Q 曲线建模。
- Evaluation contribution：以医院单侧鼻腔 P-Q 曲线为 GT，评估 P-Q 曲线误差、动态鼻阻力趋势误差、堵塞/通畅状态区分和用药前后变化捕捉能力。
- Design implication：为鼻炎、鼻中隔偏曲、鼻甲肥大和术后患者的居家客观监测提供可行的医工协同设计路径。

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
| G1 感知目标 | 从声学发射-接收信号估计单侧鼻腔 P-Q 曲线和动态鼻阻力趋势 | 第一阶段不承诺精确 CSA 重建；核心输出是阻力趋势、P-Q 曲线形态和堵塞程度 | 与医院鼻阻力仪输出的单侧 P-Q 曲线和阻力值对比 |
| G2 交互目标 | 面向居家快速自测，指导用户完成单侧鼻腔测量并记录症状 / 用药 / 时间段 | 需要定义左右鼻孔测量、闭口呼吸、堵塞发生时测量、用药前后测量流程 | Wizard-of-Oz 或低保真交互试验；与医院标准测量流程对齐 |
| G3 性能目标 | 控制 P-Q 曲线估计误差、鼻阻力趋势误差和堵塞/通畅状态分类错误 | 先建立与临床 GT 的相关性和趋势一致性，再追求绝对数值精度 | P-Q curve error、resistance MAE / correlation、trend agreement、state classification accuracy |
| G4 部署目标 | 尽量使用普通手机或低成本声学附件，支持家庭多时间点快速检测 | 目标场景包括早晚、症状发作、用药前后、术后随访；不替代临床诊断 | 测量时长、重试率、用户操作复杂度、数据质量和设备鲁棒性评估 |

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
  -> Sensors / Devices: acoustic transmitter / receiver, optional smartphone speaker / microphone, hospital rhinomanometer as GT
  -> Signal Processing: acoustic emission / recording, spectral and temporal features, calibration, denoising, quality control
  -> Inference / Recognition / Estimation: deep learning model for P-Q curve estimation, dynamic nasal resistance trend, obstruction state
  -> Interaction & Feedback: single-nostril home test protocol, symptom / medication / time-of-day logging, trend visualization
  -> User Action
  -> Logs / Ground Truth / Adaptation: clinical P-Q curve, nasal resistance value, medication state, surgical stage, symptom context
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
| 数据采集 | [x] | nosense module（`esp32_mic_speaker.ino` + `chirp_data.h`）、PQ module（`pq_i2c_reader.ino` + `read_pq_*.py`）；医院鼻阻力仪作为 GT | 医院标准单侧鼻腔 P-Q 测试同步声学采集；P/Q 与声学分时采集（U 形管一进一出两个口） | 需标准化采样率、声学耦合位置、闭口呼吸和左右鼻孔流程 |
| 信号处理 | [~] | `chirp_data.h`（48 kHz、200→12000 Hz 对数扫频）；chirp / broadband acoustic signal、spectral features、temporal features、quality control | 与临床 P-Q 曲线同步数据对齐 | 既有 chirp 管道实验可复用为声学特征探索 |
| 推理模块 | [~] | deep learning P-Q curve estimation、dynamic resistance trend estimation、obstruction state classification | 与鼻阻力仪 P-Q curve / resistance value 比较 | 当前尚未采集正式临床训练数据 |
| 反馈界面 | [ ] |  |  |  |
| 日志记录 | [ ] |  |  |  |
| GT 对齐 | [~] | 深圳大学总医院鼻阻力仪 P-Q 曲线；单侧鼻孔临床测量流程 | 离线对齐声学数据和呼吸过程 P-Q 曲线 | 伦理后可推进真实患者数据 |
| Baseline | [~] | 医院鼻阻力仪；主观鼻塞评分；用药前后变化 | 对比 P-Q curve、阻力值、症状状态和治疗响应 | baseline access 已有合作入口，待伦理和协议 |

---

### 硬件模块详情（PQ Module / nosense Module）

> 2026-09 完成两大硬件模块搭建与固件烧录：**PQ Module**（P-Q ground-truth 采集）与 **nosense Module**（声学发射-接收，原 `esp32_mic_speaker`，现定名 nosense）。此处记录核心思想与硬件拓扑，代码以文件引用为准。

#### 1. PQ Module —— P-Q ground-truth 采集

**目标**：采集单侧鼻腔经鼻压差 ΔP 与流量 Q，作为声学建模 ground truth，直接产出 Rohrer 方程 ΔP = A·Q + B·Q² 的 A/B 系数。

**气路连接（已确认）**：
- 气流方向：鼻咽 → 鼻腔 → 出气鼻孔 → 流量计 → 大气。气从鼻子吹向 PQ system（或泵吹向 PQ system），不吹向鼻咽。
- 差压变送器 **H 口 → 另一鼻孔（密封）**：读鼻咽共享腔压力 = 高压侧。
- 差压变送器 **L 口 → 出气鼻孔侧、流量计之前**：读出气鼻孔出口压力 = 低压侧。
- **H − L = 鼻咽压 − 出气鼻孔压 = 单侧鼻腔压差**（正值，对应 Rohrer ΔP）；流量计读该鼻孔 Q。
- 硬件示意：`figures/PQ-system.jpg`（已接好气管的 PQ module 实物照）。

**电气连接**：
- 主控：ESP32-S3。
- ADC：ADS1115（16-bit，I2C 地址 0x48，SCL=18 / SDA=17，400 kHz，PGA ±4.096 V，125 µV/count）。
- P 通道 = ADS1115 AIN0（差压变送器输出）；Q 通道 = ADS1115 AIN1（流量计输出）。
- 参考压力传感器 datasheet：`nose/BMP388.pdf`、`nose/BMP390.pdf`。

**固件核心逻辑**：`nose/pq_i2c_reader/pq_i2c_reader.ino`
- 单次转换轮询两路模拟量，100 Hz 输出；串口 6 列 `P_raw,Q_raw,P_voltage_V,Q_voltage_V,P,Q`。
- P/Q 标定系数 `PRESSURE_SCALE/OFFSET`、`FLOW_SCALE/OFFSET` 暂为 1/0（先当电压读），待标定填入。

**上位机**：`nose/pq_i2c_reader/read_pq_live.py`（实时滚动图 + CSV/PNG）、`nose/pq_i2c_reader/read_pq_serial.py`（无 GUI，存 CSV + 出图）。

**关键结论**：该接法测的是**单侧**鼻孔的 ΔP 与 Q，A/B 系数是单侧鼻孔阻力系数，左右鼻孔需分别测量。

#### 2. nosense Module —— 声学发射-接收

**目标**：声学传感前端。U 形管两端一孔贴麦克风、一孔贴扬声器，播放 chirp 并采集声学反射，估计鼻阻力代理特征。

**硬件**：
- 主控：ESP32（classic，Dev Module）。
- 麦克风：ICS-43434（I2S0 RX，24-bit-in-32bit，L/R 接地取 slot1）；SCK=14 / WS=15 / SD=32。
- 功放：MAX98357（I2S1 TX，16-bit）；BCLK=26 / LRC=25 / DIN=22。

**固件核心逻辑**：`esp32_mic_speaker/esp32_mic_speaker.ino`
- 采样率 48 kHz（与 chirp 一致）。
- 内置 chirp 存于 RAM：`esp32_mic_speaker/chirp_data.h`（200→12000 Hz 对数扫频，50 ms，2400 样本 int16，由 `nose/chirp_train_50ms.wav` 前 50 ms 的 float64→int16 转换生成）。
- `playChirp()` 把单声道样本复制为左右声道经 I2S1 送功放；每 2 s 自动重放一次，串口发 `P` 手动触发；放完自动静音供麦克风采集反射。
- 麦克风每 1 s 打印峰值 dBFS 与实测采样率，确认发声与反射。
- 已烧录验证：COM6，ESP32-D0WD-V3，实测 rate ≈ 48 kHz。

**关键约束**：P/Q 与声学无法同时采集——U 形管只有一进一出两个口，需分时采集。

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
| Participants / Objects / Environments | 目标为反复鼻塞、鼻炎、鼻中隔偏曲、鼻甲肥大、术前术后随访患者；先从医院可招募成人患者开始 |
| Sensors | 声学发射-接收设备或手机声学原型；医院鼻阻力仪作为 GT |
| Ground Truth 来源 | 深圳大学总医院鼻阻力仪输出的单侧鼻腔 P-Q 曲线和鼻阻力值；补充主观鼻塞评分、用药状态、手术阶段 |
| 标注规则 | 需记录左右鼻孔、胶带封闭侧、闭口呼吸、每轮呼吸时间、症状状态、用药前后、测量时间段和临床诊断 |
| Tasks / Events | 单侧鼻腔正常呼吸多轮测量、症状发作时测量、用药前后测量、术前术后复查测量 |
| Exclusion Criteria | 未定义；需考虑无法配合闭口呼吸、急性感染、严重结构异常、录音质量差、临床设备异常等 |
| Privacy / Ethics | 需要伦理审批、知情同意、音频数据和医疗信息脱敏；唐主任合作可作为后续伦理和招募入口 |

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
| E1 Technical | RQ2 | 医院单侧鼻腔 P-Q 曲线 GT + 同步声学信号 | 鼻阻力仪 P-Q 曲线 / 阻力值 | P-Q curve error、resistance MAE / correlation、trend agreement、obstruction state accuracy、failure rate | 先做医院同步采集；比较不同声学信号、特征、模型结构和质量控制策略 |
| E2 User / Task | RQ1 / RQ3 | 鼻炎 / 鼻阻塞患者；低保真居家自测流程 | 医院标准测量或人工指导测量 | 测量完成率、操作时间、重试次数、数据质量、症状/用药记录完整性 | 设计单侧鼻孔居家流程，模拟堵塞发生和用药前后测量 |
| E3 Field / Deployment | RQ3 | 家庭短期多时间点测量 + 医院复测 | 医院鼻阻力仪；主观鼻塞评分 | longitudinal trend consistency、symptom correlation、medication response detection、device robustness | 后续阶段；需要伦理和医院招募支持 |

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

- 系统有效条件：若声学发射-接收信号能稳定预测医院鼻阻力仪输出的 P-Q 曲线形态、阻力值或相对变化趋势，则可作为居家动态鼻阻力 proxy。
- 系统失败条件：声学耦合位置不稳定、闭口呼吸不规范、鼻孔封闭不严、手机/麦克风频响差异、环境噪声、呼吸强度变化、训练数据不足。
- 真实使用价值：为鼻炎、鼻中隔偏曲、鼻甲肥大和术前术后患者提供多时间点客观鼻阻力趋势，补充门诊单次测量无法覆盖的堵塞发作和用药响应。
- 边界条件：第一阶段不替代医院鼻阻力仪，不输出诊断结论；重点证明居家声学信号与 P-Q / 鼻阻力趋势存在可学习、可复现的对应关系。
- 系数拟合结论（2026-09）：B 系数沿理想 1:1 线单调增长，线性可拟合（R²=0.9984）；A 系数 6 个点分散、属巧合，无法线性拟合，需训练模型单独估计。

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
| Introduction | [~] | motivation literature review 应在 Stage 3 完成后再写入论文叙事；当前不应把缺口拖到写作阶段 | 等 Stage 3 补齐文献证据后，再压缩成 introduction 的 problem statement |
| Related Work | [~] | 已有鼻腔结构、鼻阻力、声学鼻测量、呼吸模式、ear canal acoustic reconstruction 等材料 | 整理为 nasal resistance measurement、home health monitoring、acoustic sensing、P-Q modeling |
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
| Week 7-8: 技术评估 | 正式数据；模型训练 / 测试；baseline；ablation；失败案例 | [~] | 已建立深圳大学总医院合作入口；完成本人临床鼻阻力测试体验；明确 P-Q 曲线 GT 和临床用途 | 伦理审批、GT 设备排期、声学同步采集协议仍需推进 |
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
| 2026-06-02 | 伦理审批前无法正式使用医院 GT 设备和招募患者 | Stage 8, Stage 9 | 高 | 先准备伦理材料、采集 protocol、数据脱敏方案和最小风险说明；并行做健康志愿者 / bench pilot | [~] |
| 2026-06-02 | 声学信号与 P-Q 曲线之间的可学习关系尚未被验证 | Stage 6, Stage 7, Stage 10 | 高 | 先做同步采集小样本 proof-of-concept，评估相关性和趋势一致性，再决定模型复杂度 | [~] |
| 2026-06-02 | 居家流程和医院鼻阻力标准流程存在差异 | Stage 5, Stage 6, Stage 9 | 中高 | 将临床单侧鼻孔封闭、闭口呼吸、多轮正常呼吸流程转译为可执行的居家 protocol，并设置质量控制 | [~] |
| 2026-06-02 | 手机声学信号受设备频响、姿态、环境噪声和鼻腔耦合影响 | Stage 6, Stage 7, Stage 9 | 中 | 做 cross-device / cross-environment ablation，加入校准信号、固定夹具或标准化测量流程 | [~] |
| 2026-06-02 | 目标人群仍需收窄，否则 motivation 可能过宽 | Stage 4, Stage 11, Stage 12 | 中 | 第一版聚焦反复鼻塞且需要治疗管理的鼻炎 / 鼻阻塞成人患者；儿童、老人、表达困难者作为扩展场景 | [~] |
| 2026-06-02 | motivation 目前主要来自临床合作和个人测试体验，缺少系统性文献支撑；如果不在 Stage 3 补齐，后续系统和实验可能建立在过弱场景上 | Stage 3, Stage 4, Stage 5 | 高 | 立即补 4 类文献：鼻阻塞/鼻周期的时间变化，鼻阻力 P-Q 曲线临床用途，鼻炎/慢性鼻塞治疗管理，术前术后客观评估；用文献决定 primary persona 和核心场景 | [~] |

## 决策记录

| 日期 | 决策 | 理由 | 替代方案 | 后续影响 |
|---|---|---|---|---|
| 2026-03-03 | 将 acoustic reflection 和 nasal breathing patterns 作为两条候选方向 | 两者都能利用低成本传感器，但 acoustic reflection 更容易定义结构性 GT | 只做呼吸模式识别 | 后续主线逐步转向声学反射和 CSA |
| 2026-03-10 | 把 R_nose、CSA 和 home acoustic rhinometry 作为主线核心指标 | R_nose = Δp / Q 有清晰医学含义，声学鼻测量提供可对比 baseline | 继续只做时间序列呼吸模式 | 研究从“模式识别”转向“结构 / 阻力客观估计” |
| 2026-03-24 | 用声阻抗、反射系数和 inverse scattering 解释 CSA reconstruction | 能把 chirp 反射信号和截面积变化建立理论联系 | 仅做经验特征分类 | 增强 technical contribution，但需要更严谨的实验验证 |
| 2026-03-31 | 增加 P-Q 曲线、Rohrer equation 和 resistance coefficients A/B 作为阻力解释路线 | CSA 只能描述几何，P-Q / resistance 能更直接连接鼻阻塞功能 | 只报告 CSA 和距离误差 | evaluation 需要新增压力 / 流量 GT 或临床鼻阻力仪数据 |
| 2026-06-02 | 将第一阶段主线从 CSA 声学重建调整为居家声学鼻阻力 / P-Q 曲线建模 | CSA 重建实现条件苛刻、风险高；鼻阻力 P-Q 曲线有明确临床 GT、用途和医院合作入口 | 继续以 CSA reconstruction 为核心 | 技术 claim 更可控，motivation 更贴近临床工作流，CSA 保留为结构先验 / 辅助分析 |
| 2026-06-02 | 将目标用户初步定义为反复鼻塞且需要治疗管理或术前术后随访的鼻炎 / 鼻阻塞患者 | 该人群存在日内波动、症状发作、用药前后和术后恢复等多时间点监测需求 | 面向所有普通家庭用户 | 避免 motivation 过宽，便于设计招募和 evaluation |
| 2026-09-13 | 声学发射-接收模块定名 nosense module（原 esp32_mic_speaker / 音频模块） | 需要可读的系统名用于论文，nose + sense 双关 | 继续叫音频模块 / esp32_mic_speaker | 论文与文档统一用 nosense module；代码目录保留 esp32_mic_speaker |
| 2026-09-13 | 确认 P/Q 气路：气从鼻子吹向 PQ system（鼻咽为高压侧）；H→另一鼻孔、L→出气鼻孔流量计前，H−L=单侧鼻腔压差 | 明确差压变送器极性，保证 ΔP 为正且对应 Rohrer 方程 | 泵吹向鼻咽（鼻咽为低压侧，接法相反） | PQ module 采集的是单侧鼻孔 ΔP/Q，左右鼻孔分别测 |
| 2026-09-13 | A 系数无法线性拟合（6 点分散，属巧合），改由训练模型估计；B 系数线性可拟合（R²=0.9984） | B 沿 1:1 线单调增长、A 不满足，说明 A 需要更强先验/模型 | A、B 都用线性拟合 | Stage 10 建模改为：B 用声学特征线性回归，A 用深度学习/先验模型 |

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

### Week 7

- 完成：与深圳大学总医院唐志元副主任建立初步合作入口；唐主任支持医工结合，并确认鼻阻力 / 声反射作为辅助评估手段有临床意义，尤其是不同时间段鼻腔堵塞状态不同，居家多时间点量化数据有价值。
- 完成：体验医院鼻阻力测试流程：封闭一侧鼻孔，口鼻覆盖硅胶状模具，闭口后使用另一侧鼻孔多轮正常呼吸，系统输出单侧鼻腔 P-Q 曲线表征鼻阻力。
- 完成：明确临床用途：判断病情轻重、指导手术方案、评估治疗用药效果、鉴别功能性与器质性鼻塞。
- 证据：外部合作记录；本人临床测量体验；深圳大学总医院 ENT 合作入口。
- 遇到的问题：伦理审批前无法正式使用 GT 设备和招募患者；居家声学测量流程需要从医院标准流程转译；声学信号和 P-Q 曲线之间的可学习关系仍需小样本验证。
- 下周计划：优先完成 Stage 3 motivation literature review，再准备伦理前最小采集 protocol。文献需要回答四个问题：谁需要居家多时间点鼻阻力监测；鼻阻塞是否有足够时间变化；鼻阻力 / P-Q 曲线是否能指导治疗或术后评估；主观鼻塞和客观阻力是否存在偏差。

### Week 8（2026-09）

- 完成：搭建并烧录 **PQ Module**（ESP32-S3 + ADS1115 采集差压变送器 P 与流量计 Q，100 Hz 串口输出）；确认气路接法（气从鼻子吹向 PQ system，鼻咽为高压侧，H−L=单侧鼻腔压差）。
- 完成：**nosense module**（原 esp32_mic_speaker）固件改为播放内置 chirp（48 kHz、200→12000 Hz、50 ms，存于 RAM），并烧录验证（COM6，实测 rate≈48 kHz）。
- 完成：确认 A/B 系数拟合结论——B 线性可拟合（R²=0.9984），A 分散属巧合、需训练模型。
- 证据：`figures/PQ-system.jpg`；`nose/pq_i2c_reader/pq_i2c_reader.ino`；`esp32_mic_speaker/esp32_mic_speaker.ino`、`esp32_mic_speaker/chirp_data.h`。
- 遇到的问题：P/Q 与声学需分时采集（U 形管只有一进一出两个口）；P/Q 标定系数尚未填入。
- 下周计划：P/Q 标定；设计声学特征 → A/B 系数的建模（B 线性回归 + A 模型）；准备医院 GT 分时采集 protocol。
