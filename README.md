# 绘梦 · Paint Film

**绘梦是一套在 Mac 上制作手绘风三维动画的 Agent Skill。** 你可以让 Agent 设计分镜、编排动作、试拍和导出，也可以直接用命令行渲染。

![六秒分镜中的三个瞬间，纸鹤染上花田、掠过海面、飞向星球](docs/preview.webp)

这三个画面来自同一段六秒动画。纸鹤掠过铅笔画的花田，花朵沿着它的飞行轨迹染上颜色。浪头卷过镜头，花田变成海面。镜头继续拉远，海面弯成一颗开花的星球。

[下载 ZIP](https://github.com/FYQPRO/paint-film/archive/refs/heads/main.zip) · [查看 Skill](SKILL.md) · [分镜与制作指南](references/制作.md)

## 让颜色跟着动作走

开场只有纸鹤和绸带带着颜色。纸鹤飞到哪里，颜色就铺到哪里，最后才染到远山和天空。

![纸鹤飞过黑白花海，颜色由近及远铺开](docs/bloom.webp)

画面由 Metal 在本地逐帧渲染。每个工程都保留分镜表和场景源码，可以单独改动一个镜头。安装后，可以把下面这段话发给支持本地 Skill 的 Agent。

> 用 $paint-film 做一段六秒的竖屏动画。纸鹤从黑白花田飞向海面，镜头拉远，星球上开出花朵。先给我看三个关键帧和无声样片。

## 在 Mac 上使用

需要支持 Metal 的 Mac、可用的 Apple Clang（C++20 和 macOS SDK）、Python 3、支持 libx264 的 FFmpeg 和 ffprobe。渲染在本地完成，无需下载模型或安装模拟器。

### 安装到 Codex

以下命令使用 `$CODEX_HOME/skills`，未设置时使用 `~/.codex/skills`。如果已有同名 Skill，先确认要保留的版本，避免覆盖自己的修改。

```bash
skill_root="${CODEX_HOME:-$HOME/.codex}/skills"
mkdir -p "$skill_root"
git clone https://github.com/FYQPRO/paint-film.git "$skill_root/paint-film"
pf="$skill_root/paint-film/scripts/film.py"
"$pf" doctor
```

也可以下载 ZIP，解压后将含有 `SKILL.md` 的目录改名为 `paint-film`，放到 Agent 能读取的技能目录。若解压后脚本丢失执行权限，在该目录下运行 `chmod +x scripts/film.py`。使用其他 Agent 时，按其本地技能加载方式配置，并确保它能在 Mac 上运行命令。

### 直接运行

在仓库根目录打开终端。以下示例会新建独立工程，渲染三张关键帧组成的预览图，再导出六秒无声样片。

```bash
pf="$PWD/scripts/film.py"
"$pf" doctor
"$pf" new "工程/花与潮" --scenes short
"$pf" plan "工程/花与潮"
"$pf" still "工程/花与潮" --at 0.767 2.433 5.6 --columns 3 --edge 252 --samples 8 --out "审片/花与潮.jpg"
"$pf" render "工程/花与潮" --draft --out "审片/花与潮.mp4"
```

样片通过后，可在同一终端导出正式版。

```bash
"$pf" render "工程/花与潮" --out "成片/花与潮.mp4"
"$pf" check "成片/花与潮.mp4"
```

若预检找不到已有的编码工具，可用环境变量 `FF` 和 `FP` 分别指定 FFmpeg、ffprobe 的绝对路径。工具不会自动下载安装，也不会覆盖同名工程或输出。

## 从样片到自己的故事

![彩色运河、雪地画纸、向日葵花田与海上鲸跃](docs/classic.webp)

| 想做的事 | 从这里开始 |
| --- | --- |
| 换画幅 | 创建工程时用 `--aspect 9:16` 或 `--aspect 1:1`，默认横屏 `16:9` |
| 更换分镜 | `--scenes short` 试拍 6 秒，`--scenes classic` 生成 80.2 秒的八段分镜，`--scenes lanterns:6,custom:4` 组合两个镜头 |
| 调整节奏 | 在工程的 `分镜.json` 中编辑动作截取、镜头时长、调色和转场 |
| 设计新动作 | 在工程的 `创作.hpp` 中编写几何、动作与相机轨迹，参考 [制作指南](references/制作.md) |
| 加入声音 | 导出时用 `--audio` 指定自己的音源。默认无声，仓库不附音轨 |

正式横屏默认输出 **1920 × 1080、60 fps、H.264、Rec.709**。每帧做 8 次时空采样，从 2560 × 1440 缩小。导出会检查时码并解码整片。若 FFmpeg 支持 SSIM，正式版还会抽取最多 32 帧，对照压缩前后的画面。

每个新工程都包含一套独立源码。修改单片时，直接改工程里的文件即可。渲染会编译和执行工程代码，使用外部工程前请先检查源码。
