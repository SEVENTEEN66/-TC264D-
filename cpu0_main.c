/*********************************************************************************************************************
* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC264 开源库的一部分
*
* TC264 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          cpu0_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.8.0
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-09-15       pudding            first version
********************************************************************************************************************/


#pragma section all "cpu0_dsram"
#include "Cpu0_Main.h"


// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU0的RAM中

uint8 led_state = 0;               //设置led1的状态(0为亮,1为灭),
uint32 g_tick_10ms = 0;            //用来存储系统运行时间的,它的意义是目前系统运行了(g_tick_5ms*5)ms
uint8 sw_state = 0;                //用来存储两个按键的状态,嗯...,但是没什么用,具体见while(TRUE)的第一句的注释


uint8 subject=1;                   //科目几 1-4//.h里面设为全局变量，在其他文件能查看和更改它的值

uint8 subject_flag=0;              //科目 开始的标志位

//600以下跑不了
int16 rate=700;//1400              //电机的pwm,正为前进
float radian=20;                    //舵机的pwm,正为右转，负为左转

//int16 rate=1400;//1400           //电机的pwm,正为前进
//float radian=20;                 //舵机的pwm,正为右转，负为左转








int core0_main(void)
{
    /********************************************初始化**********************************************************/


    clock_init();             // 获取时钟频率<务必保留>
    debug_init();             // 初始化默认调试串口
    // 此处编写用户代码 例如外设初始化代码等


    myfunc_init();            //初始化自定义函数，这是用户编写的初始化函数，可能包含一些特定的硬件初始化或变量设置。
    uart_receiver_init();     //192--992--1792,[0]方向; [1]速度; [2] WSA按下最大，松开最小
    servo_angle(0);           //设置舵机角度为0，初始化舵机位置
    //motor_duty(1000);       //200hz,pwm=1000,50ms,编码器22
    pit_ms_init(CCU60_CH0, 10);// 初始化定时器中断，设置CCU60_CH0通道的中断周期为10毫秒 初始化 CCU6_0_CH0 ms
    //CCU60_CH0 是 TC264D 微控制器中的一个定时器通道(CH0 表示通道0。每个 CCU6 模块有多个通道，包括 CH0 和 CH1。这些通道可以独立配置和使用)
    cpu_wait_event_ready();   // 等待所有核心初始化完毕,确保多核处理器环境下的同步。
    gps_display_init();  // 在程序开始时调用一次,tft显示gps打点
    encode_init();


    scheduler_init();


    /*******************************************while循环*******************************************************/
    while (TRUE)
    {
        // 此处编写需要循环执行的代码
        scheduler_run();//调度器
    }
}






/*
        sw_state = get_switch1() | (get_switch2() << 1);
        //获取两个开关的状态，并将其存储在 sw_state 变量中。
        //get_switch1() 和 get_switch2() 是获取开关状态的函数。
        //| 是按位或运算符，用于将两个开关的状态合并成一个值。
        //(get_switch2() << 1) 是将第二个开关的状态左移一位，以便与第一个开关的状态合并。
        //例如，如果第一个开关按下，状态为1，第二个开关按下，状态为2，则 sw_state 为3。
        //printf("sw_state=%d\n", sw_state);
        //在串口打印开关状态
        */

        /*串口输出遥控器六个通道
        printf("CH1-CH6 data: ");
        for(int i = 0; i < 6; i++)
        {
            printf("%d ", uart_receiver.channel[i]);         // 串口输出6个通道数据
        }
        printf("\r\n");
        */




        /*运行时间数据测试
        sprintf(buffer,"rate :%-5d",rate);//获取电机的实时占空比并格式化为字符串存储在buffer中
        tft180_show_string(0, 2*16, buffer);//在TFT180显示屏的第三行(一个字的大小是16,所以第三行是y=2*16),显示电机的实时占空比。
        sprintf(buffer,"radian:%-5f",radian);//获取电机的实时占空比并格式化为字符串存储在buffer中
        tft180_show_string(0, 3*16, buffer);//在TFT180显示屏的第三行(一个字的大小是16,所以第三行是y=2*16),显示电机的实时占空比。


        sprintf(buffer,"g-time1 :%-5d",(g_tick_5ms-time1));//获取(系统运行时间-转弯完成的瞬间时间)并格式化为字符串存储在buffer中
        tft180_show_string(0, 4*16, buffer);//放在第五行
        sprintf(buffer,"total-300:%-5d",(uint32)(time_total-300>0?time_total-300:0));//获取time_total(去的时间)并格式化为字符串存储在buffer中
        tft180_show_string(0, 5*16, buffer);//第六行
        sprintf(buffer,"result:%f",(uart_receiver.channel[0] - 992)/40.0);//获取{(系统运行时间-转弯完成的瞬间时间)>time_total(去的时间)}的结果并格式化为字符串存储在buffer中
        tft180_show_string(0, 6*16, buffer);//第七行
        */

        /*pi数据测试
        sprintf(buffer,"go_ki:%.2f",go_ki_total);//获取(系统运行时间-转弯完成的瞬间时间)并格式化为字符串存储在buffer中
        tft180_show_string(0, 2*16, buffer);//放在第三行
        sprintf(buffer,"radian_pi:%.2f",radian_go_pi);//获取time_total(去的时间)并格式化为字符串存储在buffer中
        tft180_show_string(0, 3*16, buffer);//第四行
        sprintf(buffer,"return_ki:%.2f",return_ki_total);//获取{(系统运行时间-转弯完成的瞬间时间)>time_total(去的时间)}的结果并格式化为字符串存储在buffer中
        tft180_show_string(0, 4*16, buffer);//第五行
        sprintf(buffer,"return_pi:%.2f",radian_return_pi);
        tft180_show_string(0, 5*16, buffer);//第六行
        */

        /*gnss数据测试
        sprintf(buffer,"wd:%.4f",gnss.latitude);
        tft180_show_string(0, 2*16, buffer);
        sprintf(buffer,"jd:%.4f", gnss.longitude);
        tft180_show_string(0, 3*16, buffer);
        sprintf(buffer,"direction:%.2f", gnss.direction);
        tft180_show_string(0, 4*16, buffer);
        sprintf(buffer,"num:%d", gnss.satellite_used);
        tft180_show_string(0, 5*16, buffer);
        */

        /*按键测试
        sprintf(buffer,"key1:%d ,key2:%d",gpio_get_level(KEY1),gpio_get_level(KEY2));
        tft180_show_string(0, 2*16, buffer);
        sprintf(buffer,"key3:%d ,key4:%d",gpio_get_level(KEY3),gpio_get_level(KEY4));
        tft180_show_string(0, 3*16, buffer);
        sprintf(buffer,"swi1:%d ,swi2:%d",get_switch1(),get_switch2());
        tft180_show_string(0, 4*16, buffer);

        */


/*
IFX_INTERRUPT(cc60_pit_ch0_isr, 0, CCU6_0_CH0_ISR_PRIORITY)
//中断处理函数，用于处理CCU60_CH0通道的中断  0：参数表示这个中断服务函数绑定到CPU0核心(这里不确定,还需要再看一下其他例程的代码)
//CCU6_0_CH0_ISR_PRIORITY：设置该中断的优先级
{
    interrupt_global_enable(0);//开启中断嵌套,这允许在处理当前中断时，更高优先级的中断可以打断当前中断处理程序
    pit_clear_flag(CCU60_CH0); //清除CCU60_CH0通道的中断标志位,这是必要的操作,否则中断会持续触发

    g_tick_10ms ++;             //每5ms加一次,因此它的意义是目前系统运行了(g_tick_5ms*5)ms
    period_control();          //遥控器控制函数(ctrl+鼠标左键点进去具体查看)
}
*/


#pragma section all restore




