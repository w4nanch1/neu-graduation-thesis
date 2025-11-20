#include "gm6020_can/canbus.h"
#include <string.h>

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <stdint.h>
#include <math.h>
#include <time.h>
#include <ros/ros.h>
#include <robomaster_gm6020_ros/MotorMessage.h>

#include <iostream>
#include <queue>
#include <deque>
#include <mutex>

#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <pthread.h>

using namespace std;

float setting_speed1;        // 设置旋转电机速度
float setting_speed2;        // 设置摆动电机速度
float setting_angle1;        // 设置旋转电机角度范围
float setting_angle2;        // 设置摆动电机保持角度

float pid_p;    //pid参数设置
float pid_i;
float pid_d;


float glb_angle1;
mutex glb_angle1_lock;
float glb_angle2;
mutex glb_angle2_lock;

int direction1 = 1;      // 旋转方向标记（用于测试方向改变时点云的错位情况）
int direction2 = 1;  

ros::Publisher motor_pub1;   // 电机话题发布器
ros::Subscriber motor_sub1;   // 电机话题接收器
ros::Publisher motor_pub2;   // 电机话题发布器
ros::Subscriber motor_sub2;   // 电机话题接收器

int dev = 0;
int cpot0 = 0;
int cpot1 = 1;
Can_Msg  txmsg[100];
Can_Msg  rxmsg[100];


#define LIMIT_MIN_MAX(x, min, max) (x) = (((x) <= (min)) ? (min) : (((x) >= (max)) ? (max) : (x)))


typedef struct
{
    float kp;
    float ki;
    float kd;
    float i_max;
    float out_max;

    float ref;    // target value
    float fdb;    // feedback value
    float err[2]; // error and last error

    float p_out;
    float i_out;
    float d_out;
    float output;
} pid_struct_t;

typedef struct
{
    int16_t target_volt;
    uint16_t fdb_enc;
    int16_t fdb_rpm;
    int16_t fdb_current;
} motor_ctrl_t;

pid_struct_t motor_pid;  // 电机PID值全局变量
motor_ctrl_t glb_motor1;  // 单机反馈的数据和要发送给旋转电机的数据
motor_ctrl_t glb_motor2;  // 单机反馈的数据和要发送给摆动电机的数据

// pid参数初始化函数
static void pid_init(pid_struct_t *pid, float kp, float ki, float kd,
                     float i_max, float out_max)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->i_max = i_max;
    pid->out_max = out_max;
}

// pid计算函数
static float pid_calc(pid_struct_t *pid, float ref, float fdb)
{
    pid->ref = ref;
    pid->fdb = fdb;
    pid->err[1] = pid->err[0];
    pid->err[0] = pid->ref - pid->fdb;

    pid->p_out = pid->kp * pid->err[0];
    pid->i_out += pid->ki * pid->err[0];
    pid->d_out = pid->kd * pid->err[0] - pid->err[1];
    LIMIT_MIN_MAX(pid->i_out, -pid->i_max, pid->i_max);

    pid->output = pid->p_out + pid->i_out + pid->d_out;
    LIMIT_MIN_MAX(pid->output, -pid->out_max, pid->out_max);
    return pid->output;
}

// CAN信号发送函数，发送给电机
static void *can_send_thread1(void *arg)
{

    float target_rpm = setting_speed1;

    pid_init(&motor_pid, 10, 2, 0, 30000, 30000); 
    //pid_init(&motor_pid, 40, 3, 0, 30000, 30000);

    glb_motor1.target_volt = 0;

    Can_Msg txframe[100000];     // 发送给电机的报文

    memset(&txframe[0],0,sizeof(txframe[0]));
    txframe[0].ID = 0x2FF; // 电机接受报文标识符 1-4 0x1FF 2-7 0x2FF
    txframe[0].DataLen = 8;  // 报文长度
    int i=0; 
    bool get_angle1 = false;

    while (1)
    {
        if(i++%10==0)
        {
            // glb_motor.target_volt 为16位数据，右移8位将高八位赋值给data[4]
            txframe[0].Data[2] = (glb_motor1.target_volt >> 8) & 0xff;  
            txframe[0].Data[3] = (glb_motor1.target_volt) & 0xff;     // 低8位赋值给data[5]


            int ret = CAN_Transmit(dev, cpot0, txframe, 1, 100); // 使用CAN_Transmit发送消息
            //CAN_Transmit(u32 devNum, u32 chNum, P_Can_Msg canmsg, u32 items, u32 timeou);

            if (ret != 1)
            {
                printf("Send Error frame\n!");
                break;
            }
        }
        glb_angle1_lock.lock();

        if(int(glb_angle1) == setting_angle1 || get_angle1 == true ){
            target_rpm = 0;

            get_angle1 = true;

            if (glb_angle1 > setting_angle1) 
            {
                target_rpm = -1;
                // direction = 1;
            }

            if (glb_angle1 < setting_angle1) 
            {
                target_rpm = +1;
                // direction = 0;
            }
        }
        else
        {
            target_rpm = setting_speed1;
            // direction = 0;
        }

        if(target_rpm > 0) direction1 = 1;
        else direction1 = 0;

        robomaster_gm6020_ros::MotorMessage msg;
        msg.angle = glb_angle1;
        msg.direction = direction1;
        motor_pub1.publish(msg);

        cout << msg.angle << "!!!!!!!!!!" << msg.direction << endl;

            
        glb_angle1_lock.unlock();

        glb_motor1.target_volt = pid_calc(&motor_pid, target_rpm, glb_motor1.fdb_rpm);
        
        usleep(100);  // us
    }

    return NULL;
}

static void *can_send_thread2(void *arg)
{

    float target_rpm = setting_speed2; // setting_speed 全局变量，在主函数设置

    pid_init(&motor_pid, 10, 2, 0, 30000, 30000); 
    //pid_init(&motor_pid, 40, 3, 0, 30000, 30000);

    glb_motor2.target_volt = 0;

    Can_Msg txframe[100000];     // 发送给电机的报文

    memset(&txframe[0],0,sizeof(txframe[0]));
    txframe[0].ID = 0x2FF; // 电机接受报文标识符 1-4 0x1FF 2-7 0x2FF
    txframe[0].DataLen = 8;  // 报文长度
    int i=0; 

    bool get_angle2 = false;

    while (1)
    {
        if(i++%10==0)
        {
            // glb_motor.target_volt 为16位数据，右移8位将高八位赋值给data[4]
            txframe[0].Data[4] = (glb_motor2.target_volt >> 8) & 0xff;  
            txframe[0].Data[5] = (glb_motor2.target_volt) & 0xff;     // 低8位赋值给data[5]


            int ret = CAN_Transmit(dev, cpot1, txframe, 1, 100); // 使用CAN_Transmit发送消息
            //CAN_Transmit(u32 devNum, u32 chNum, P_Can_Msg canmsg, u32 items, u32 timeou);

            if (ret != 1)
            {
                printf("Send Error frame\n!");
                break;
            }
        }
        glb_angle2_lock.lock();

        // if (glb_angle2 > 177 + setting_angle2/2) //357
        // {
        //     target_rpm = -setting_speed2;
        //     // direction = 1;
        // }

        // if (glb_angle2 < 183 - setting_angle2/2) //3
        // {
        //     target_rpm = setting_speed2;
        //     // direction = 0;
        // }

        // if(target_rpm > 0) direction2 = 1;
        // else direction2 = 0;

        // robomaster_gm6020_ros::MotorMessage msg;
        // msg.angle = glb_angle2;
        // msg.direction = direction2;
        // motor_pub2.publish(msg);

        if(int(glb_angle2) == setting_angle2 || get_angle2 == true ){
            target_rpm = 0;

            get_angle2 = true;

            if (glb_angle2 > setting_angle2) 
            {
                target_rpm = -1;
                // direction = 1;
            }

            if (glb_angle2 < setting_angle2) 
            {
                target_rpm = +1;
                // direction = 0;
            }
        }
        else
        {
            target_rpm = setting_speed2;
            // direction = 0;
        }

        if(target_rpm > 0) direction2 = 1;
        else direction2 = 0;

        robomaster_gm6020_ros::MotorMessage msg;
        msg.angle = glb_angle2;
        msg.direction = direction2;
        motor_pub2.publish(msg);

        cout << msg.angle << "!!!!!!!!!!" << msg.direction << endl;

            
        glb_angle2_lock.unlock();

        glb_motor2.target_volt = pid_calc(&motor_pid, target_rpm, glb_motor2.fdb_rpm);
        
        usleep(100);  // us
    }

    

    return NULL;
}

// CAN信号读取函数，接收从电机反馈来的帧数据，主要是记录当前的角度值存放至全局变量 glb_angle 中
static void *can_recv_thread1(void *arg)
{
    Can_Msg rxframe[100];  // 接受的CAN信号的数据
    memset(&rxframe[0],0,sizeof(rxframe[0]));

    int nbytes;

    while (1)
    {
        // 使用CAN_Receive函数接收CAN数据
        nbytes = CAN_Receive(dev, cpot0, rxframe, 10000, 100);

        if (nbytes = 1)
        {
            // 左移运算符 高八位数据左移八位再与低八位数据做或运算

            glb_motor1.fdb_enc = ((rxframe[0].Data[0]) << 8 | rxframe[0].Data[1] & 0xff);     // 角度
            glb_motor1.fdb_rpm = ((rxframe[0].Data[2]) << 8 | rxframe[0].Data[3]);     // 转速
            glb_motor1.fdb_current = ((rxframe[0].Data[4]) << 8 | rxframe[0].Data[5]);     // 电流

            glb_angle1_lock.lock();      // 加锁，写入当前角度值
            glb_angle1 = glb_motor1.fdb_enc * 360 / 8192.0;
            //glb_angle1 = fmod(glb_motor1.fdb_enc * 360 / 8192.0, 360);
            glb_angle1_lock.unlock();
            printf("enc:%d rpm:%d angle:%.2lf\n", glb_motor1.fdb_enc, glb_motor1.fdb_rpm, glb_angle1);
            printf("%x,%x\n", rxframe[0].Data[0] ,rxframe[0].Data[1] & 0xff);
        }
    }

    return NULL;
}

static void *can_recv_thread2(void *arg)
{
    Can_Msg rxframe[100];  // 接受的CAN信号的数据
    memset(&rxframe[0],0,sizeof(rxframe[0]));

    int nbytes;

    while (1)
    {
        // 使用CAN_Receive函数接收CAN数据
        nbytes = CAN_Receive(dev, cpot1, rxframe, 10000, 100);

        if (nbytes = 1)
        {
            // 左移运算符 高八位数据左移八位再与低八位数据做或运算

            glb_motor2.fdb_enc = ((rxframe[0].Data[0]) << 8 | rxframe[0].Data[1] & 0xff);     // 角度
            glb_motor2.fdb_rpm = ((rxframe[0].Data[2]) << 8 | rxframe[0].Data[3]);     // 转速
            glb_motor2.fdb_current = ((rxframe[0].Data[4]) << 8 | rxframe[0].Data[5]);     // 电流

            glb_angle2_lock.lock();      // 加锁，写入当前角度值
            glb_angle2 = glb_motor2.fdb_enc * 360 / 8192.0;
            //glb_angle2 = fmod(glb_motor2.fdb_enc * 360 / 8192.0, 360);
            glb_angle2_lock.unlock();
            printf("enc:%d rpm:%d angle:%.2lf\n", glb_motor2.fdb_enc, glb_motor2.fdb_rpm, glb_angle2);
            printf("%x,%x\n", rxframe[0].Data[0] ,rxframe[0].Data[1] & 0xff);
        }
    }

    return NULL;
}


void canCallback(robomaster_gm6020_ros::MotorMessage motor_data) {
    ROS_INFO("Received CAN command: ");
}

int main(int argc, char *argv[])
{
    ros::init(argc, argv, "motorcan_ctr_node");
    ros::NodeHandle nh;

    motor_pub1 = nh.advertise<robomaster_gm6020_ros::MotorMessage>("motor1_data", 1000);
    motor_sub1 = nh.subscribe<robomaster_gm6020_ros::MotorMessage>("motor1_cmd", 1000, canCallback);
    motor_pub2 = nh.advertise<robomaster_gm6020_ros::MotorMessage>("motor2_data", 1000);
    motor_sub2 = nh.subscribe<robomaster_gm6020_ros::MotorMessage>("motor2_cmd", 1000, canCallback);

    nh.param<float>("/setting_speed1", setting_speed1, 20);
    nh.param<float>("/setting_speed2", setting_speed2, 20);
    nh.param<float>("/setting_angle1", setting_angle1, 360);
    nh.param<float>("/setting_angle2", setting_angle2, 180);
    nh.param<float>("/pid_p", pid_p, 10);
    nh.param<float>("/pid_i", pid_i, 2);
    nh.param<float>("/pid_d", pid_d, 0);

    cout<<"motor1 speed: "<<setting_speed1<<endl;
    cout<<"motor1 angle: "<<setting_angle1<<endl;
    cout<<"motor2 speed: "<<setting_speed2<<endl;
    cout<<"motor2 angle: "<<setting_angle2<<endl;

    int devs,ret;
    Can_Config cancfg;
    devs = CAN_ScanDevice();                 //扫描CAN设备
    printf("CAN_ScanDevice = %d\r\n",devs);
    if(devs <= 0) return -1;
    ret = CAN_OpenDevice(dev,cpot0);        //打开通道0(CAN1)
    printf("CAN_OpenDevice0 = %d\r\n",ret);
    if(ret != 0) return -1;
    printf("CAN_OpenDevice0 succeed!!\r\n");
    ret = CAN_OpenDevice(dev,cpot1);        //打开通道1(CAN2)
    printf("CAN_OpenDevice1 = %d\r\n",ret);
    if(ret != 0) return -1;
    printf("CAN_OpenDevice1 succeed!!\r\n");
    cancfg.model = 0;
    cancfg.configs = 0;
    cancfg.baudrate = 1000000;  //设置波特率500k(500*1000)
    cancfg.configs |= 0x0001;  //接通内部匹配电阻
    cancfg.configs |= 0x0002;  //开启离线唤醒模式
    cancfg.configs |= 0x0004;  //开启自动重传

    ret = CAN_Init(dev,cpot0,&cancfg);         //初始化CAN1
    printf("CAN_Init0 = %d\r\n",ret);
    if(ret != 0) return -1;
    printf("CAN_Init0 succeed!!\r\n");
    CAN_SetFilter(dev,cpot0,0,0,0x20A,CAN_SFF_MASK,1);    //设置接收0x20B数据

    ret = CAN_Init(dev,cpot1,&cancfg);     //初始化CAN2
    printf("CAN_Init1 = %d\r\n",ret);
    if(ret != 0) return -1;
    printf("CAN_Init1 succeed!!\r\n");
    CAN_SetFilter(dev,cpot1,0,0,0x20B,CAN_SFF_MASK,1);    //设置接收所有数据
    //CAN_SetFilter(u32 devNum, u32 chNum, char namber, char type, u32 ftID, u32 ftMask, char enable);

    if(ret != 0) return -1;

    pthread_t thread_send;
    pthread_t thread_recv;
    pthread_create(&thread_send, NULL, can_send_thread1, NULL);  // CAN信号发送线程
    pthread_create(&thread_send, NULL, can_send_thread2, NULL);  // CAN信号发送线程
    pthread_create(&thread_recv, NULL, can_recv_thread1, NULL);  // CAN信号接受线程
    pthread_create(&thread_recv, NULL, can_recv_thread2, NULL);  // CAN信号接受线程

    cout<<"Motor Start."<<endl;

    ros::spin();

    CAN_CloseDevice(dev,cpot0);            //关闭CAN1
    CAN_CloseDevice(dev,cpot1);            //关闭CAN2
    return 0;
}
