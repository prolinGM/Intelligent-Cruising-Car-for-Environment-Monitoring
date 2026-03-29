#include "stdio.h"
#include "stm32f10x.h"
#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "pwm.h"
#include "tb6612fng.h"
#include "track.h"
#include "timer.h"
#include "sg90.h"
#include "hc_sr04.h"
#include "led.h"


//速度
u16 a, b, c, d, speed = 2880;	//40%速度
//蓝牙
extern u8  USART_RX_BUF[USART_REC_LEN];	//接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16 USART_RX_STA;  							//接收状态标记
//超声波
extern float length_res[3];	//用来存放测距结果（0:前进 1:左45度 2:右45度）
//标志位
u8 lanya,xunji,bizhang;

int main(void)
{
	a = b = c = d = 0 ;
	
	delay_init();						//延时初始化
	uart_init(9600);				//串口初始化
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);	//设置中断优先级分组为组2：2位抢占优先级，2位响应优先级
	PWM_Init();
	TB6612FNG_GPIO_Init();
	TRACK_GPIO_Init();
//	TIM3_Int_Init(4799,0);
	SG90_Init();						//舵机初始化（超声波）
	HCSR04_Init();					//超声波定时器初始化（超声波）

	while(1)
	{
		//蓝牙数据接收判断函数
		if(USART_RX_STA&0x8000)	//判断中断接收标志位（蓝牙模块使用USART3）
		{
			xunji=USART_RX_BUF[0]; bizhang=USART_RX_BUF[0];
			
			if( USART_RX_BUF[0]<=0x09 )
			{
				switch(USART_RX_BUF[0])      //接收并读取蓝牙发送过来的第二个数，改变车的行驶状态
				{
					case(0x00):	{	TB6612FNG_CarStop();					a=b=c=d=speed;									}	break;	//小车停止(0)
					case(0x01):	{	TB6612FNG_CarTurnfront();			a=b=c=d=speed;									}	break;	//小车前进(1)
					case(0x02):	{	TB6612FNG_CarTurnback();			a=b=c=d=speed;									}	break;	//小车后退(2)
					case(0x03):	{	TB6612FNG_CarTurnleft();			a=b=speed-1000;	c=d=speed+1000;	}	break;	//小车左转(3)
					case(0x04):	{	TB6612FNG_CarTurnright();			a=b=speed+1000;	c=d=speed-1000;	}	break;	//小车右转(4)
					case(0x05):	{	TB6612FNG_CarAnticlockwise();	a=b=c=d=speed;									}	break;	//小车逆时针(5)
					case(0x06):	{	TB6612FNG_CarClockwise();			a=b=c=d=speed;									}	break;	//小车顺时针(6)
					case(0x07):	{	if(speed<6000)  speed+=300;				  }	break;	//小车加速100(7)
					case(0x08):	{	if(speed>1000)  speed-=300;				  }	break;	//小车减速100(8)
					case(0x09):	{	speed=3000;									  			}	break;	//小车恢复默认速度2880(9)
					default:		{	TB6612FNG_CarStop();	a=b=c=d=speed;}	break;	//小车停止0
				}
				PWM_CarGo(a, b, c, d);
			}
			USART_RX_STA=0;//标志位清0，准备下次接收
		}
		if( xunji == 0x10 ) { speed=1600; Track(); }	//循迹
		if( bizhang == 0x11 ) { speed=1500; HCSR04(); }	//避障
  }
}


