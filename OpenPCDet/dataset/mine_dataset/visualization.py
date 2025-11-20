import numpy as np
import open3d as o3d
import argparse

parser = argparse.ArgumentParser()
parser.add_argument('--data_path', '-D', type=str, required=True)
args = parser.parse_args()

def read_kitti_bin_point_cloud(bin_file):
    # 加载.bin文件
    point_cloud_np = np.fromfile(bin_file, dtype=np.float32).reshape(-1,4)
    # 仅使用X, Y, Z坐标，忽略反射率
    point_cloud_o3d = o3d.geometry.PointCloud()
    point_cloud_o3d.points = o3d.utility.Vector3dVector(point_cloud_np[:, :3])
    # 设置所有点为白色
    point_cloud_o3d.colors = o3d.utility.Vector3dVector(np.ones((len(point_cloud_np), 3)))
    return point_cloud_o3d

def visualize_point_cloud(point_cloud_o3d):
    # 创建一个可视化窗口
    vis = o3d.visualization.Visualizer()
    vis.create_window(window_name="KITTI Point Cloud", width=1000, height=1000)
    # 设置窗口的背景为黑色
    opt = vis.get_render_option()
    opt.point_size = 1.0
    opt.background_color = np.asarray([0, 0, 0])
    # 将点云数据加入可视化窗口
    vis.add_geometry(point_cloud_o3d)
    # 进行可视化
    vis.run()
    vis.destroy_window()


if __name__ == "__main__":
    point_cloud_o3d = read_kitti_bin_point_cloud('./bin/data1_3.bin')
    visualize_point_cloud(point_cloud_o3d)
