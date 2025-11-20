import open3d as o3d
import os 
import numpy as np
import argparse


parser = argparse.ArgumentParser(description="conver parameters")
parser.add_argument('--withIntensity', '-wI', type=bool, default=True, required=False)
parser.add_argument('--rotateOrder', '-R', type=int, nargs=3, required=True, help="交换xyz轴位置")
args = parser.parse_args()

def convertFun(inputPath, outputPath, args):
    if inputPath[-3:] != 'pcd': 
        return 
    try:
        with open(inputPath, 'r', encoding='utf-8') as f:
            lines = f.readlines()
    except Exception as e:
        print(f"Error reading file: {inputPath}")
        print(e)
    # 找到数据开始的行
    data_start = 0
    for i, line in enumerate(lines):
        if line.startswith("DATA"):
            data_start = i + 1
            break
    data = []
    for i in range(data_start, len(lines)):
        values = lines[i].strip().split()
        if args.withIntensity:
            data.append([float(values[0]), float(values[1]), float(values[2]), float(values[3])])
        else:
            data.append([float(values[0]), float(values[1]), float(values[2])])
    order = tuple(args.rotateOrder)
    point_cloud = np.array(data, dtype=np.float32)
    point_cloud = point_cloud[:, order]
    point_cloud.tofile(outputPath)

# def convertFunWithOpen3d(inputPath, outputPath):
#     # 读取PCD文件
#     point_cloud = o3d.io.read_point_cloud(inputPath)
    
#     # 将点云数据保存为BIN格式
#     o3d.io.write_point_cloud(outputPath, point_cloud)

def convertAndMerge(inputList, outputPath, args):
    inputPathList = os.listdir(inputList)
    data = []

    for i in range(len(inputPathList)):
        inputPath = inputPathList[i]
        if inputPath[-3:] != 'pcd' or inputPath[5] == '_': 
            continue
        with open(os.path.join(inputList,inputPath), 'r', encoding='utf-8') as f:
            lines = f.readlines()
        # 找到数据开始的行
        data_start = 0
        for i, line in enumerate(lines):
            if line.startswith("DATA"):
                data_start = i + 1
                break
        for i in range(data_start, len(lines)):
            values = lines[i].strip().split()
            if args.withIntensity:
                data.append([float(values[0]), float(values[1]), float(values[2]), float(values[3])])
            else:
                data.append([float(values[0]), float(values[1]), float(values[2])])
    point_cloud = np.array(data, dtype=np.float32)
    point_cloud.tofile(outputPath)

listDir = os.listdir()
listname = [listDir[i] for i in range(len(listDir)) if listDir[i].startswith("scan")]
listname = sorted(listname)
print(f"Now {listname} are under process")

for i in range(len(listname)):
    filename = os.listdir(listname[i])
    binDir = os.path.join(os.getcwd(), listname[i], f'kitti-bin{i+1}')
    if not os.path.exists(binDir):
        os.makedirs(binDir)
    for j in range(len(filename)):
        if filename[j][5] == '_': # 去掉含sum的
            break
        inputPath = os.path.join(os.getcwd(), listname[i], filename[j])  
        outputPath = os.path.join(os.getcwd(), listname[i], f'kitti-bin{i+1}', filename[j][:-4]+".bin")
        convertFun(inputPath, outputPath, args)
    print(f"Convert Succeed: {listname[i]}")
    convertAndMerge(listname[i], os.path.join(listname[i], f'kitti-bin{i+1}', "cloud_sum.bin"), args)
    print(f"Merge Succeed : {listname[i]}")
 
print("PCD文件成功转换为BIN格式")
