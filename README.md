# LiDAR-based 3D Object Detection for Mining Environment

A graduation thesis project focusing on 3D object detection in mining environments using LiDAR point cloud data. This project implements a complete pipeline from data collection, annotation, model training to real-time detection.

## Overview

This project aims to detect and classify objects (such as support structures and coal) in mining tunnel environments using LiDAR-based 3D object detection. The system integrates hardware design (mechanical structure for LiDAR mounting), data collection, dataset annotation, model training with OpenPCDet framework, and real-time detection capabilities.

## Project Structure

```
neu-graduation-thesis/
├── graduationProject/
│   ├── 2D/                    # 2D CAD drawings (mechanical design)
│   ├── 3D/                    # 3D CAD models (SolidWorks files)
│   ├── calibration/           # LiDAR calibration tools
│   ├── control/               # ROS-based control system
│   └── OpenPCDet/             # 3D object detection framework
│       ├── dataset/           # Custom mining dataset
│       └── pcdet/             # Detection models and training code
├── thesis/
│   ├── paper.pdf              # Thesis paper
│   ├── slides/                # Presentation slides and demo video
│   └── assets/                # Figures and visualizations
└── README.md
```

## Dataset Construction

We built a custom dataset for mining environment detection with two main object classes:
- **Support**: Support structures in mining tunnels
- **Coal**: Coal objects

The dataset annotation process was performed using labelCloud, a 3D point cloud annotation tool. The annotation interface allows precise 3D bounding box labeling in point cloud data.

![Dataset Annotation](thesis/assets/annotaion2.png)
*Dataset annotation process using labelCloud for 3D bounding box labeling*

## Detection Results

The trained model successfully detects and classifies objects in mining tunnel environments. The detection results show accurate 3D bounding boxes overlaid on point cloud data, with different colors representing different object classes.

![Detection Results](thesis/assets/pc1.png)
*3D object detection results on point cloud data*

## Demo Video

A demonstration video showing the real-time detection system in action:

**Demo Video**: [`thesis/slides/video.mp4`](thesis/slides/video.mp4)

*The video demonstrates the real-time 3D object detection system processing LiDAR point cloud data in mining tunnel environments.*

## Installation

### Prerequisites

- Python 3.7+
- CUDA-capable GPU
- ROS (for real-time detection)
- SolidWorks (for viewing CAD files)

### Setup OpenPCDet

Refer to the [OpenPCDet installation guide](OpenPCDet/pcdet/docs/INSTALL.md) for detailed setup instructions.

## Usage

### Training

```bash
cd OpenPCDet/pcdet
python tools/train.py --cfg_file cfgs/models/your_model.yaml
```

### Testing

```bash
python tools/test.py --cfg_file cfgs/models/your_model.yaml --ckpt path/to/checkpoint.pth
```

### Real-time Detection
```bash
# Launch ROS nodes for LiDAR data acquisition and detection
cd control/ctrl/HesaiLiDAR_ws
catkin_make
source devel/setup.bash
roslaunch your_package detection.launch
```

## Results

The model achieves satisfactory detection performance on the custom mining dataset. Detailed quantitative results and analysis can be found in the thesis paper (`thesis/paper.pdf`).

**Note**: This is a graduation thesis project. The complete methodology, experimental results, and analysis are documented in `thesis/paper.pdf`.

