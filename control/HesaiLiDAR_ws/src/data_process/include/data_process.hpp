 #ifndef _DATA_PROCESS_H_
#define _DATA_PROCESS_H_

#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <time.h>

#include <pcl/io/pcd_io.h>
#include <pcl/point_types.h>
#include <pcl/filters/conditional_removal.h>
#include <pcl/common/centroid.h>
#include <pcl_conversions/pcl_conversions.h>
#include <pcl/point_cloud.h>
#include <pcl/common/transforms.h>
#include <pcl/visualization/pcl_visualizer.h>

#include <ros/ros.h>
#include <sensor_msgs/PointCloud2.h>
#include <data_process/MotorMessage.h>
#include <std_msgs/Int8.h>

#include <yaml-cpp/yaml.h>

using namespace std;
using namespace Eigen;

class DataProcess
{
public:
    DataProcess(ros::NodeHandle n);
    ~DataProcess(){};    
    void angle1_callback(const data_process::MotorMessage data);
    void angle2_callback(const data_process::MotorMessage data);
    void cloud_callback(const sensor_msgs::PointCloud2::ConstPtr& cloud_msg);
    void scan_callback(const sensor_msgs::PointCloud2::ConstPtr& scan_msg);
    
private:      
    ros::NodeHandle nh;

    bool angle1_init;
    bool angle2_init;

    ros::Subscriber scan_sub;
    ros::Subscriber angle_sub1;      //旋转电机角度
    ros::Subscriber angle_sub2;      //摆动电机角度
    ros::Subscriber cloud_c_sub;     //一圈点云

    
    ros::Publisher cloud_c_pub;     
    ros::Publisher motor_m_pub;   //采集模式（摆动电机位置）
    ros::Publisher motor_start_pub;   //电机旋转
    

    std_msgs::Int8 motor_mode;                 //摆动位置模式
    int circle;               //扫描圈数
    float angle1_last;           //旋转电机上一时刻角度
    float angle1_now;            //当前角度
    float angle2_last;           //摆动电机上一时刻角度
    float angle2_now;            //当前角度

    pcl::PointCloud<pcl::PointXYZI>::Ptr scan;             //一次扫描
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud_c;     //一圈三维点云
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud_c_now;   //当前一帧点云
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud_mode;   //各mode下点云
    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud_sum;    //世界坐标系下整体点云
    
    Eigen::Affine3f transform1;  //旋转电机矩阵
    Eigen::Affine3f T2;    //mode2标定矩阵
    Eigen::Affine3f T3;    //mode3标定矩阵


    std::string path_start;
    string path_sn;
    string path_time;    
    int sn; //点云次序

    YAML::Node config;
    std::ofstream f;
};

#endif
