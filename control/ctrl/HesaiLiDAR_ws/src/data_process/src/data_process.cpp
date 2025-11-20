#include "data_process.hpp"
#include "data_process_member.cpp"

int main(int argc,char **argv)
{
    ros::init(argc, argv, "data_process");
    ros::NodeHandle nh;
    DataProcess dp(nh);
    ros::MultiThreadedSpinner s(4);  
    ros::spin(s);  
    return 0;
}