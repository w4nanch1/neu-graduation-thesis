#include "data_process.hpp"

DataProcess::DataProcess(ros::NodeHandle n):nh(n),scan(new pcl::PointCloud<pcl::PointXYZI>()),cloud_c(new pcl::PointCloud<pcl::PointXYZI>()),cloud_c_now(new pcl::PointCloud<pcl::PointXYZI>()),cloud_mode(new pcl::PointCloud<pcl::PointXYZI>()),cloud_sum(new pcl::PointCloud<pcl::PointXYZI>())
{
    string file_path = "/myProjects/graduationProject/control/ctrl/HesaiLiDAR_ws/src/data_process/config/config.yaml";
    config = YAML::LoadFile(file_path);

    motor_mode.data = 1
    circle = 0;
    angle1_last = angle1_now = 0;
    angle2_last = angle2_now = 0;

    time_t setTime;
    time(&setTime);
    tm* ptm =localtime(&setTime);
    path_time=to_string(ptm->tm_year+1900+(ptm->tm_mon+1)/12)+"Y"+to_string((ptm->tm_mon+1)%12)+"M"+to_string(ptm->tm_mday)+"D"+to_string(ptm->tm_hour)+"H"+to_string(ptm->tm_min)+"M";
    string command="mkdir -p /myProjects/graduationProject/control/ctrl/HesaiLiDAR_ws/pcl/"+path_time;
    system(command.c_str());
    sn = 0;

    angle_sub1 = nh.subscribe<data_process::MotorMessage>("motor1_angle", 1000, &DataProcess::angle1_callback, this);
    angle_sub2 = nh.subscribe<data_process::MotorMessage>("motor2_angle", 1000, &DataProcess::angle2_callback, this);
    scan_sub = nh.subscribe<sensor_msgs::PointCloud2>("/hesai/pandar", 10, &DataProcess::scan_callback, this);
    cloud_c_sub = nh.subscribe<sensor_msgs::PointCloud2>("/cloud_c", 10, &DataProcess::cloud_callback, this);

    // 标定矩阵读取
    // vector<double> vec_e_p=config["ECHOPlatformCalibrationMat"].as<vector<double>>();
    // vector<double> vec_l_p=config["LidarPlatformCalibrationMat"].as<vector<double>>();

    // for(int i=0;i<4;i++)
    // {
    //     for(int j=0;j<4;j++)
    //     {
    //         T_l_p(i,j) =vec_l_p[4*i+j];
    //         T_e_p(i,j)=vec_e_p[4*i+j];
    //     }   
    // } 

    // T_we=Matrix4f::Identity();



    angle1_init = false;
    angle2_init = false;

    cloud_c_pub = nh.advertise<sensor_msgs::PointCloud2>("/cloud_c", 5);
    motor_m_pub = nh.advertise<std_msgs::Int8>("/motor_mode", 5);
    motor_start_pub = nh.advertise<std_msgs::Int8>("/motor_start", 5);

    cout<<file_path<<endl;
}

void DataProcess::angle1_callback(const data_process::MotorMessage data) {
    //angle1_last = angle1_now;
    angle1_now = data.angle;

    if(data.angle == 0){
        angle1_init = true;
    }
    
}

void DataProcess::angle2_callback(const data_process::MotorMessage data) {
    //angle2_last = angle2_now;
    angle2_now = data.angle;
    
    if(motor_mode.data == 1 && data.angle == 330){
        angle2_init = true;
        motor_start_pub.publish(motor_mode);
    }
    if(motor_mode.data == 2 && data.angle == 60){
        angle2_init = true;
        motor_start_pub.publish(motor_mode);
    }
    if(motor_mode.data == 3 && data.angle == 240){
        angle2_init = true;
        motor_start_pub.publish(motor_mode);
    }
}

void DataProcess::scan_callback(const sensor_msgs::PointCloud2::ConstPtr& scan_msg)
{

    if(angle1_init==false || angle1_init==false)
    {
        return;
    }

    cout<< "mode" << motor_mode << " start" <<endl;

    pcl::PointCloud<pcl::PointXYZI>::Ptr cloud_now(new pcl::PointCloud<pcl::PointXYZI>);

    pcl::fromROSMsg(*scan_msg, *scan);
    
    float now = angle1_now;
    float last = angle1_last;
    angle1_last = angle1_now;

    transform1 = Eigen::Affine3f::Identity();
    transform1.rotate(Eigen::AngleAxisf(now, Eigen::Vector3f::UnitX()));

    *cloud_c += *scan;
    scan->clear();

    if(now < last){
        circle++;
        if(circle%5==0){
            pcl::io::savePCDFileASCII (config["file_path"].as<string>()+path_time+"/cloud_init_mode"+to_string(motor_mode.data)+to_string(circle)+".pcd", *cloud_c);
            
            //去除LiDAR自身
            pcl::ConditionOr<pcl::PointXYZI>::Ptr range_condition(new pcl::ConditionOr<pcl::PointXYZI>());
            range_condition->addComparison(pcl::FieldComparison<pcl::PointXYZI>::ConstPtr(new pcl::FieldComparison<pcl::PointXYZI>("x", pcl::ComparisonOps::GT,config["LiDARSize"]["xMax"].as<double>())));  //GT表示大于
            range_condition->addComparison(pcl::FieldComparison<pcl::PointXYZI>::ConstPtr(new pcl::FieldComparison<pcl::PointXYZI>("x", pcl::ComparisonOps::LT, config["LiDARSize"]["xMin"].as<double>())));  //LT表示小于
            range_condition->addComparison(pcl::FieldComparison<pcl::PointXYZI>::ConstPtr(new pcl::FieldComparison<pcl::PointXYZI>("y", pcl::ComparisonOps::GT, config["LiDARSize"]["yMax"].as<double>()))); 
            range_condition->addComparison(pcl::FieldComparison<pcl::PointXYZI>::ConstPtr(new pcl::FieldComparison<pcl::PointXYZI>("y", pcl::ComparisonOps::LT, config["LiDARSize"]["yMin"].as<double>())));  
            range_condition->addComparison(pcl::FieldComparison<pcl::PointXYZI>::ConstPtr(new pcl::FieldComparison<pcl::PointXYZI>("z", pcl::ComparisonOps::GT,config["LiDARSize"]["zMax"].as<double>())));  
            range_condition->addComparison(pcl::FieldComparison<pcl::PointXYZI>::ConstPtr(new pcl::FieldComparison<pcl::PointXYZI>("z", pcl::ComparisonOps::LT, config["LiDARSize"]["zMin"].as<double>())));  
            pcl::ConditionalRemoval<pcl::PointXYZI> condition;
            condition.setCondition(range_condition);
            condition.setInputCloud(cloud_c);  
            condition.setKeepOrganized(true);
            condition.filter(*cloud_c);
            
            sensor_msgs::PointCloud2 cloud_c_talker;
            pcl::toROSMsg(*cloud_c, cloud_c_talker);
            

            cloud_c_talker.header.frame_id="cloud_c";
            cloud_c_pub.publish(cloud_c_talker);
            cout<< "mode" << motor_mode << ": cloud width"<<cloud_c->width<<endl;  
            
            cloud_c->clear();
        }
        
        else{
            switch(motor_mode.data){
                case 1:
                    motor_mode.data = 2;
                    circle = 0;
                    angle2_init = false;
                    motor_m_pub.publish(motor_mode);
                    cout<< "mode" << motor_mode << " start" <<endl;
                    break;

                case 2:
                    motor_mode.data = 3;
                    circle = 0;
                    angle2_init = false;
                    motor_m_pub.publish(motor_mode);
                    cout<< "mode" << motor_mode << " start" <<endl;
                    break;

                case 3:
                    motor_mode.data = 4;
                    circle = 0;
                    angle2_init = false;
                    motor_m_pub.publish(motor_mode);
                    cout<< "mode" << motor_mode << " start" <<endl;
                    break;
                
            }
        }
    }
}

void DataProcess::cloud_callback(const sensor_msgs::PointCloud2::ConstPtr& cloud_msg)
{
    int i = 0;
    float test;

    pcl::fromROSMsg(*cloud_msg, *cloud_c_now);
    *cloud_mode += *cloud_c_now;
    pcl::io::savePCDFileASCII (config["file_path"].as<string>()+path_time+"/cloud_c_mode"+to_string(motor_mode.data)+to_string(circle)+".pcd", *cloud_c_now);
    cloud_c_now->clear();
    
    if(circle == 5){
        i++;
        pcl::io::savePCDFileASCII (config["file_path"].as<string>()+path_time+"/cloud_mode"+to_string(motor_mode.data)+".pcd", *cloud_mode);

        switch(i){
            case 1:
                *cloud_sum += *cloud_mode;
                cloud_mode->clear();
                break;
            case 2:
                //mode2坐标统一
                T2 = Eigen::Affine3f::Identity();
                T2.rotate(Eigen::AngleAxisf(test, Eigen::Vector3f::UnitX()));
                *cloud_sum += *cloud_mode;
                cloud_mode->clear();
                break;
            case 3:
                //mode3坐标统一
                T3 = Eigen::Affine3f::Identity();
                T3.rotate(Eigen::AngleAxisf(test, Eigen::Vector3f::UnitX()));
                *cloud_sum += *cloud_mode;
                pcl::io::savePCDFileASCII (config["file_path"].as<string>()+path_time+"/cloud_sum.pcd", *cloud_sum);
                cloud_mode->clear();
                cloud_sum->clear();
                break;
        }
    }

}