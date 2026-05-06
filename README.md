# VST3 插件需求文档

## 1. 项目概述

### 1.1 项目名称
- 插件名称：PENGUIN
- 代号（可选）：PG-01

### 1.2 背景与目标
- 解决的问题：在后期处理阶段，当制作人希望让声音产生细微的不稳定与呼吸感时，传统的 LFO 或 automation 往往过于机械或明显，难以实现自然、持续的“人性化动态”。
- 目标用户：音乐制作人、混音工程师、独立音乐人。
- 核心价值：使得MIDI或audio（特别是机械感强烈的MIDI) 听起来更不确定，有呼吸感和人性

### 1.3 项目范围
- 本期包含：VST3 音频插件：支持在主流 DAW 中加载并处理 stereo audio。

动态响应处理模块：根据输入信号的能量变化对音频进行非线性响应，使声音产生“呼吸感”与轻微不稳定性。

Soft Saturation / Waveshaping：用于在不同输入强度下产生细微音色变化，增加情绪层次。

Drift 模块（慢速随机调制）：对关键参数进行极低速、非周期性的微小扰动，使声音产生自然的不稳定感。

Memory / Residue 模块：对强音产生短暂的能量残留，使动态变化更加连续和有机。（energy smoothing
以及nonlinear response）

Tone 控制：简单的音色倾向控制（如 Warm ↔ Bright）。

Dry / Wet Mix 控制：允许用户混合原始信号与处理信号。

参数自动化支持：所有核心参数可被 DAW 自动化。

基础预设（Preset）：提供若干典型使用场景预设（如 Subtle Humanize、Breathing Motion 等）。

AB对比
- 本期不包含：多段处理（Multiband Processing）

传统压缩器参数体系（Ratio / Attack / Release / Knee）

Tempo Sync / 节拍同步调制

复杂调制矩阵或模块化路由

Reverb / Delay 等空间类效果

AI 分析或自动混音功能

授权系统 / 商业发行功能

跨平台格式（如 AU / AAX）

---

## 2. 产品定位与用户

### 2.1 目标用户画像
- 用户类型：电子音乐制作人、流行混音用户、内容创作者。
- 使用场景：①母带阶段微调（Master Bus Subtle Processing）
在母带处理的最后阶段，为整体混音增加细微的不稳定性与动态呼吸感，使声音从“静态平衡”转向“有机流动”。
机械化 MIDI 音乐的自然化处理
②针对由 MIDI 或高度量化（quantized）产生的音乐，在不破坏节奏结构的前提下，增加微观层面的动态变化与人性化细节。
③情绪段落过渡增强（Pre-drop / Bridge / Outro）
在歌曲关键情绪转折点，通过轻微的动态扰动与能量残留，使听感更具有“紧张感”“不稳定感”或“呼吸停顿”。
④长音与氛围声部的生命感增强（Pads / Ambience）
为持续音（pad、drone、reverb tail 等）增加细微漂移与动态起伏，避免声音过于静止或“数码化”。
- 用户痛点：①声音过于“干净”和“稳定”，缺乏生命感
在完成混音后，整体声音虽然平衡，但缺乏微观层面的动态变化，听感趋于静态和机械。
②传统工具的“人性化”效果过于明显或不可控
LFO 和 automation 往往呈现周期性或人为痕迹，难以实现自然、非重复的细微变化。
③压缩与饱和工具偏向“控制”而非“表达”
Compressor 和 saturation 更关注响度和音色，而非动态情绪的细腻变化。
④难以在 Master 阶段进行“微量但有效”的调整
现有工具要么变化过强（破坏整体平衡），要么变化过弱（听感无差异），缺乏“刚刚好”的中间地带。
⑤缺乏一个“一步到位”的整体性解决方案
需要组合多个插件（LFO、filter、saturation、automation）才能实现类似效果，流程复杂且难以统一控制。

### 2.2 核心使用流程
- 流程 A：插入插件至 Master 轨道
选择一个基础预设（如 Subtle Breath 或 Humanize Mix）
调整 Drive（控制整体情绪强度）
微调 Feel（决定响应的“紧张或放松”）
使用 Mix 控制效果强度 → 完成
- 流程 B：插入插件至 Master 轨道
设置较低 Drive，建立基础处理
调整 Drift（增加轻微不稳定感）
根据段落（如副歌前/过渡段）微调 Feel 或 Memory
使用 DAW 自动化（可选）进行细微变化 → 完成
- 流程 C：插入插件并设置初始参数
启用 A/B 对比
调整 Mix / Tone 以避免过度处理
在不同音量和监听环境下检查整体变化
保持 subtle 但可感知的提升 → 导出

### 2.3 成功指标（可量化）
- 体验指标：新用户在 3–5 分钟内可通过预设 + 少量参数调整，获得可感知但不过度的“呼吸感”变化。
用户无需理解传统压缩器参数（如 Ratio / Attack / Release），即可完成有效设置。
在 A/B 对比下，用户能够稳定感知到“更有生命感 / 更不机械”的整体变化，而非明显效果痕迹。
插件在 Master 轨道上使用时，不破坏整体混音平衡（无明显音量突变或音色失真）。
- 性能指标：在 48kHz / 512 buffer 条件下，单实例 CPU 占用 ≤ 2%（中端 CPU）
插件引入的额外延迟（latency）接近 0（或 ≤ 1 ms）
参数快速调整时无爆音（click / pop）或明显失真
插件可稳定加载、保存状态，并在 DAW 重启后正确恢复参数
- 声音与效果指标：在低到中等 Drive（如 0–30%）范围内，效果保持 subtle 且连续可控，无突变或 artifacts。
Drift 与 Memory 模块在默认范围内不产生可感知的周期性（避免 LFO 感）。
在关闭插件后（bypass），整体响度差异控制在 ±1 dB 内（避免误判效果来自音量变化）。
插件在不同类型音源（MIDI、pad、full mix）上均能产生一致的“动态呼吸感”，而非依赖特定素材。

---

## 3. 功能需求

### 3.1 功能清单（MVP）
- Drive 模块（非线性动态响应）
基于输入信号强度的 soft saturation / waveshaping
不同输入能量下产生连续音色变化
- Feel 模块（动态响应控制）
基于 envelope follower 调整响应速度与强度
控制“温和 ↔ 紧张”的动态行为
- Drift 模块（慢速随机调制）
非周期、低频随机变化
对 Drive / Feel 产生细微扰动
- Memory 模块（能量残留）
对输入信号的能量进行短时积累
产生轻微动态延续与“呼吸尾感”
- Tone 控制（基础音色倾向）
简单高低频倾向调节（warm ↔ bright）
- Dry / Wet 混合控制（Mix）
 参数自动化支持（DAW Automation）
 基础预设系统（Presets）
如：Subtle Breath / Humanize / Unstable Air
- Bypass（旁通）
- A/B 状态对比
### 3.2 参数与自动化
- 可自动化参数列表：Drive（情绪强度），Feel（动态响应），Drift（不稳定性），Memory（能量残留），Tone（音色倾向），Mix（干湿比例），Output Gain（输出增益）
- 参数范围/默认值：
  - Drive：范围：0.0 – 1.0，默认值：0.25
  - Feel：范围：0.0 – 1.0，默认值：0.4
  - Drift：范围：0.0 – 1.0，默认值：0.15
  - Memory：范围：0.0 – 1.0，默认值：0.2
  - Tone：范围：-1.0 – +1.0，默认值：0.0
  - Mix：范围：0.0 – 1.0，默认值：0.5
- 参数平滑策略：所有连续参数均采用平滑处理，避免 zipper noise、click/pop 等伪影，平滑策略需在“响应速度”与“听感连续性”之间取得平衡，对于时间相关参数（如 Memory、Drift），优先使用结构性平滑而非简单插值。
1️⃣Drive / Feel / Tone / Mix（核心控制参数）
平滑方式：一阶指数平滑（Exponential Smoothing）
时间常数：20–50 ms
实现方式（概念）：y[n] = y[n-1] + α * (target - y[n-1])
设计目的：避免快速调参时产生失真或爆音，保持参数对演奏/自动化的响应灵敏度
2️⃣ Drift（非周期随机调制）
平滑方式：连续随机信号生成（smooth random / 插值噪声），叠加低速指数平滑
更新速率：0.1 – 1 Hz
平滑时间常数：100–300 ms
设计目的：消除 step 感和离散跳变，避免产生可感知周期（LFO 感），保持“自然不稳定”而非“调制效果”
3️⃣ Memory（能量残留）
平滑方式：Envelope-based smoothing（包络跟随器）
内部参数：Attack：5–20 ms，Release：100–300 ms
设计目的：通过时间惯性实现动态连续性，使能量变化具有“滞后感”和“呼吸尾感”，避免使用简单插值造成不自然响应
4️⃣ Output Gain（输出增益）
平滑方式：指数或线性平滑
时间常数：50–100 ms
设计目的：防止音量突变引发 click/pop，保证 A/B 对比时听感稳定

### 3.3 预设系统
- 预设分类：
Subtle / Mastering：低强度、母带级处理，用于整体“呼吸感”和微动态增强
Humanize / Natural：轻微不稳定性与动态变化，用于减少机械感
Unstable / Tension：增强不稳定与紧张感，适用于过渡段或情绪 buildup
Ambient / Texture：强调 Memory 与 Drift，用于氛围、长音和尾部处理
- 出厂预设数量：16 个。
- 预设保存/加载规则：
支持宿主 DAW 的预设系统（VST3 参数状态存储）
插件内部支持预设保存与加载
内部格式采用 JSON 存储，包含：①参数值集合②预设名称③插件版本号（Versioning）④参数兼容字段（用于未来升级）
- 示例预设：
Subtle Breath
Gentle Motion
Humanize Mix
Soft Instability
Pre-Drop Tension
Floating Air
Memory Bloom
Fragile Pulse

### 3.4 状态管理
- 插件状态需持久化的数据：全部参数值、A/B 当前页、UI 缩放比、最后使用预设名，插件内部版本号。
- 会话恢复行为：项目重开后恢复到上次保存状态；参数顺序和 ID 保持稳定。
- 版本兼容策略（旧项目可打开）：新增参数只能追加，废弃参数保留映射并使用兼容默认值。

---

## 4. 音频处理需求

### 4.1 音频 I/O
- 输入通道配置（mono/stereo/sidechain）：mono、stereo（MVP 不支持 sidechain，插件主要用于母带与总线处理，优先支持标准 stereo 信号路径）。
- 输出通道配置：与输入一致，不进行通道扩展或重构（无 mid/side 或多通道输出）。
- 支持的采样率：44.1k / 48k / 88.2k / 96k / 192k。
- 支持的 buffer size：16 ~ 4096 samples。

### 4.2 DSP 处理逻辑
- 核心算法描述（Core Algorithm）：
基于 Envelope Follower（包络跟随） 的动态检测，用于感知输入信号的瞬时能量变化
结合 Level-dependent Waveshaping（动态依赖的非线性处理），在不同输入强度下产生连续音色与动态变化
引入 Slow Random Modulation（非周期随机调制），对动态响应参数进行细微扰动，增加不稳定性
使用 Energy Memory（能量残留机制），对信号强度进行短时积累，使动态变化具有时间惯性与连续性
通过 简单滤波（Tone shaping） 对整体音色进行轻微倾向调整
- 处理顺序（Processing Chain）
Input
 → Envelope Analysis
 → Memory Integration
 → Drift Modulation
 → Dynamic Waveshaping (Drive + Feel)
 → Tone Shaping
 → Mix (Dry/Wet)
 → Output Gain
 → Output
- 模块说明（Processing Stages）
1️⃣ Envelope Analysis
检测输入信号能量（Peak 或 RMS）
输出平滑包络，用于驱动后续动态响应
2️⃣ Memory Integration
对 envelope 进行时间上的积累（带 release）
生成一个“滞后版本”的动态控制信号
用于增强连续性与“呼吸尾感”
3️⃣ Drift Modulation
生成低频、非周期随机信号
对动态控制参数（如 Drive / Feel）进行微小扰动
不直接调制音频信号，避免产生明显 modulation 痕迹
4️⃣ Dynamic Waveshaping（核心模块）
根据输入信号强度 + 动态控制信号
调整 waveshaping 曲线（如 tanh / soft clip）
实现“输入越强 → 性格越明显”的非线性响应
5️⃣ Tone Shaping
简单一阶滤波（LP / HP 或 tilt EQ）
调整整体音色倾向（warm ↔ bright）
6️⃣ Mix（Dry/Wet）
原始信号与处理信号线性混合
用于控制整体效果强度
7️⃣ Output Gain
补偿整体响度变化
用于 A/B 公平对比
- 关键参数对声音的影响（Parameter → Perception）：
  - Drive：
    增加非线性处理强度
    低值：几乎透明，仅轻微动态变化
    高值：情绪更明显，声音更“贴近”
  - Feel：
    控制动态响应速度与敏感度
    低值：变化平缓、稳定
    高值：更敏感，动态更紧张、易产生“呼吸起伏”
  - Drift：
    增加非周期性不稳定
    低值：几乎不可察觉
    高值：产生轻微漂移与不安感（但不形成节奏）
  - Memory:
    增加动态变化的时间延续
    低值：响应直接、干净
    高值：变化更连贯，有“残留感”
  - Tone:
    调整音色倾向
    负值：更温暖、柔和
    正值：更明亮、清晰
  - Mix:
    控制效果强度
    低值：更自然、接近原始
    高值：效果更明显

### 4.3 质量与稳定性
- 延迟要求（latency）：插件设计为 零延迟（Zero Latency）或接近零延迟（≤ 1 ms），不引入 lookahead 或额外缓冲处理。
- 过采样/抗混叠策略（如有）：Soft Clip 模块支持 2x 过采样（默认关闭，节省 CPU）。
- 防爆音/防 NaN 机制：参数平滑、denormal 处理、数值钳制、异常值回退到安全默认值；在所有支持采样率与 buffer size 组合下：不产生 NaN / Inf 数值，不出现爆音（click / pop），不发生音频中断或异常输出。
- 数值精度：内部处理采用 32-bit floating point（最低要求），支持宿主 DAW 的 64-bit processing（如可用）。


### 4.4 MIDI（如适用）
- MIDI 输入需求：无。
- MIDI 输出需求：无。
- 支持的消息类型（Note/CC/Program Change 等）：无。

---

## 5. UI/UX需求

### 5.1 界面结构
- 主界面模块：
中央控制区：Drive、Feel（核心参数，主视觉）
辅助控制区：Drift、Memory、Tone
输出控制区：Mix、Output Gain
顶部工具栏：Preset、A/B、Bypass
- 参数分组：
Core：Drive、Feel
Life：Drift、Memory
Tone：Tone
Output：Mix、Output Gain
- 交互优先级：
Drive / Feel 作为最重要参数，需视觉突出（尺寸更大 / 居中）
Drift / Memory 为次级控制，视觉弱化
Mix 用于最终控制，放置在输出区域

### 5.2 交互细节
- 基础操作：
鼠标拖动调整参数
滚轮微调
Shift + 拖动：精细调节
双击：恢复默认值
Cmd / Ctrl + 点击：输入精确数值
- 参数交互逻辑：
Drive 与 Feel 为主要交互路径（推荐用户优先调整）
Drift 与 Memory 默认较低，仅用于“添加生命感”
Mix 用于限制整体效果强度，作为安全控制
- A/B 对比：
一键切换两组参数状态
切换时参数变化需平滑过渡（无 click/pop）
- Tooltip / 参数提示：
悬停约 300 ms 显示说明
内容包括：
参数名称
简要感知描述（如 “adds subtle instability”）
当前数值

### 5.3 视觉规范
- 风格关键词：
Minimal / Calm / Organic / Low-interference
- 视觉原则：
不强调“处理”，而强调“状态”
不使用强烈动态视觉反馈（避免误导用户认为效果很强）
UI 应传达“微妙但有效”的感觉
- 配色建议：
默认暗色主题（深灰 / 柔和对比）
使用低饱和色（如暖灰、冷蓝）
核心参数可使用轻微强调色（但不过亮）
- 可读性要求：
最小字号 ≥ 12 px
关键参数对比度清晰
避免视觉噪声（no clutter）
### 5.4 尺寸与缩放
- 默认窗口尺寸：800 × 500（或类似紧凑比例）
- 可缩放范围：75% – 150%
- 高 DPI 支持：支持 Retina / HiDPI，优先使用矢量绘制（vector-based UI）


---

## 6. 兼容性与平台要求

### 6.1 插件格式与宿主
- 插件格式：VST3。
- 目标 DAW（Cubase/Live/FL/Logic via wrapper 等）：Cubase 13+、Ableton Live 11+、FL Studio 21+、Reaper 7+。
- 最低宿主版本：支持 VST3 SDK 对应的主流版本（2022 年后版本优先）。

### 6.2 操作系统
- Windows 版本要求：Windows 10 22H2 或更高（x64）。
- macOS 版本要求：macOS 12 Monterey 或更高。
- Apple Silicon 支持：原生 arm64 + Rosetta 兼容。

### 6.3 工程与依赖
- 框架选择：JUCE（C++17）。
- 编译器版本要求：MSVC 2022、Xcode 15+。
- 第三方库清单：JUCE（GUI/AudioPluginHost）、Catch2（测试，可选）。

---

## 7. 性能与资源约束

### 7.1 CPU 占用目标
- 空载占用：小于 0.2%。
- 典型场景占用：48kHz/512 buffer，小于 1.0%。
- 极限场景占用：96kHz/64 buffer，小于 3%。

### 7.2 内存占用目标
- 初始化内存：小于 10 MB。
- 运行峰值内存：小于 20 MB。

### 7.3 实时安全约束
- 音频线程禁用操作（锁/IO/分配等）：禁止动态内存分配、文件 IO、互斥锁等待、系统调用阻塞。
- 跨线程通信策略：无锁队列传递 Meter 数据，参数使用原子变量和双缓冲快照。

---

## 8. 测试与验收

### 8.1 测试范围
- 单元测试：参数映射、平滑器、状态序列化反序列化。
- 集成测试：多 DAW 扫描、加载、自动化回放、工程重开一致性。
- 音质回归测试：粉噪/脉冲/音乐片段离线比对，检查增益曲线与失真变化。

### 8.2 验收标准
- 功能验收标准：所有参数可自动化且无跳变；A/B、旁通、预设功能稳定可用。
- 性能验收标准：满足第 7 章 CPU/内存目标；连续运行 2 小时无崩溃。
- 兼容性验收标准：目标 DAW 中通过扫描并可保存/重开工程且参数一致。

### 8.3 Bug 分级与处理
- 严重级别定义：P0（崩溃/损坏工程）、P1（核心功能不可用）、P2（可绕过问题）、P3（UI 或文案问题）。
- 修复时限：P0 24 小时、P1 3 天、P2 7 天、P3 合并到下个小版本。

---

## 9. 发布与运维

### 9.1 版本策略
- 版本号规则：SemVer（MAJOR.MINOR.PATCH）。
- 发布节奏：每 2 周 Beta 更新一次，稳定版每 6~8 周发布。

### 9.2 打包与签名
- Windows 签名要求：使用 EV 证书对安装包和二进制签名。
- macOS 签名与公证要求：Developer ID 签名并完成 notarization。

### 9.3 文档与支持
- 用户手册内容：快速上手、参数说明、典型应用链路、故障排查。
- FAQ/已知问题：DAW 扫描失败、权限问题、采样率不一致。
- 反馈渠道：GitHub Issues + 邮箱支持。

---

## 10. 项目管理

### 10.1 里程碑
- 里程碑 1：需求冻结与原型验证（1 周）。
- 里程碑 2：MVP 开发与内部测试（3 周）。
- 里程碑 3：外部 Beta 与发布候选（2 周）。

### 10.2 角色分工
- 产品：需求定义、范围管理、发布协调。
- 开发：DSP、插件框架、跨平台构建、性能优化。
- 测试：兼容性矩阵、回归测试、缺陷跟踪。
- 设计：界面视觉、交互规范、参数命名与提示文案。

### 10.3 风险与应对
- 风险 1：不同 DAW 自动化行为差异导致参数跳变。
- 风险 2：高采样率下 CPU 超预算。
- 风险 3：macOS 签名与公证流程阻塞发布时间。

---

## 11. 附录

### 11.1 术语表
- GR（Gain Reduction）：压缩器对信号施加的增益衰减量。
- Knee：压缩曲线从不压缩到压缩的过渡柔和程度。

### 11.2 参考资料
- Steinberg VST3 SDK 文档。
- JUCE Audio Plug-In 文档。
