# 墨龙

20 秒水墨短片。输出为 3840 × 2160，60 帧每秒，H.264 / AAC 立体声。共 1200 帧，帧号从 0 开始。

[English](README.md) · [影片下载](https://github.com/foxnet66/InkDragon/releases)

![墨龙动画预览](docs/preview.webp)

## 在 Linux 或 Windows 的 WSL 中重建

在仓库根目录中运行以下命令。脚本会重建缓存并覆盖同名导出文件。如果改过素材，请先保留一份工程副本。

```bash
bash render.sh
```

需要带 OpenMP 的 g++、ImageMagick（magick 或 convert）、带 libx264 的 FFmpeg 和 ffprobe。建议留出至少 2 GB 可用磁盘空间。渲染器使用 CPU。完整导出会读取附带的 48 kHz 立体声混音 score.wav。

只检查几个机位时，可按帧号渲染 1280 × 720 的 PPM 预览，结果保存在 frames 目录中。

```bash
bash render.sh 60 142 247 397 538 690 794 902 1110
```

## 分镜与修改位置

| 起始帧 | 时间 | 画面 | 控制文件 |
| --- | --- | --- | --- |
| 0 | 0.00 s | 墨滴、水花、同心涟漪 | earth.h |
| 72 | 1.20 s | 墨流、扩散与聚合 | fluid.cpp、earth.h |
| 180 | 3.00 s | 山河、朱日、鹤群 | earth.h、sky.h |
| 288 | 4.80 s | 腾空和侧飞 | serpent.h、scales.h |
| 462 | 7.70 s | 入云和眼光 | serpent.h、face.h |
| 552 | 9.20 s | 迎面飞行，690 帧龙吟高潮 | face.h |
| 738 | 12.30 s | 掠过龙眼与鳞片 | face.h、scales.h |
| 828 | 13.80 s | 游龙顺时针成环 | serpent.h、seal.h |
| 1014 | 16.90 s | 题字和落印，1110 帧起定格 | seal.h、movie.cpp |

## 制作方法

art 中是为本片生成的水墨画稿，分别用于正面龙首、侧面龙首、龙爪、山水和题字。帧画面按 4K 网格直接计算，部分贴图的原始分辨率低于 4K，放大特写会保留绘画的柔和边缘。龙身沿连续脊线生成，随弧长铺放的鳞片在弯曲表面上取样。龙首采用带深度的分区网格，眼睛、上下颌、鬃毛和须线分别控制。山水用分层透视及随时间变化的雾场表现远近。书法按自定义运笔路径展开笔画。

墨流采用二维网格流体求解、颜料输运和 34 万个示踪粒子。皇冠水花使用参数曲面与抛射轨迹。须线使用阻尼弹簧链和曲线。全片采用写意动画模拟，未做全场三维流体或逐根毛发的离线物理求解。

## 声音

配乐由原创五声音阶旋律、合成的古琴与箫、弓弦音色、战鼓和管弦音源组成。龙吟、水滴、穿云、鳞片掠过、毛笔和落印音效均由程序合成。

如需更改配乐，先备份 score.wav。音乐重建需要 Python 3、NumPy、SciPy、libfluidsynth.so.3 及 TimGM6mb.sf2。音色库路径写在 orchestra.py 中，音色库本身未随包分发。

```bash
python3 orchestra.py
python3 score.py
bash mux.sh
```

最后一步复用完整渲染产生的四个 MP4 画面片段。若未进行过完整渲染，改为执行 bash render.sh。
