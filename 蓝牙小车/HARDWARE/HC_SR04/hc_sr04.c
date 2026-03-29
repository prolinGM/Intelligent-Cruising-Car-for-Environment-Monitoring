#include "hc_sr04.h"
#include "sg90.h"
#include "tb6612fng.h"
#include "pwm.h"
#include "stm32f10x.h"
#include "usart.h"
#include "delay.h"


//=============================================================================
//文件名称：hc_sr04
//功能概要：hc_sr04初始化
//参数说明：无
//函数返回：无
//=============================================================================

/*-------------------------------------------------------------------------------
舵机摆正，不断测量前方的距离；
当前方距离大于40cm时，小车前进；
当前方距离小于40cm时，停车；舵机左右摆，测两边的距离，同时判断情况。
---------当左右两边都小于40cm，但左边距离大于右边时，后退，然后左转。
---------当左右两边都小于40cm，但右边距离大于左边时，后退，然后右转。
---------当左边距离大于右边时，左转。
---------当左边距离小于右边时，右转。
任意时刻，当前方距离大于40cm时，小车前进。
---------------------------------------------------------------------------------*/

static void HCSR04_GPIO_Init()
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	//开启定时器，GPIO
	RCC_APB2PeriphClockCmd(HCSR04_ECHO_GPIO_CLK|HCSR04_ECHO_GPIO_CLK,ENABLE);
	
	//TRIG触发信号
	GPIO_InitStruct.GPIO_Pin=HCSR04_TRIG_PIN;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(HCSR04_TRIG_PORT,&GPIO_InitStruct);
	
	HCSR04_TRIG=0;
	
	//ECHO回响信号
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPD;
	GPIO_InitStruct.GPIO_Pin=HCSR04_ECHO_PIN;
	GPIO_Init(HCSR04_ECHO_PORT,&GPIO_InitStruct);
	
	HCSR04_ECHO=0;
}

// HCSR04的定时器的初始化
static void HCSR04_TIM_Init()
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
  TIM_ICInitTypeDef TIM_ICInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	// 开启定时器时钟,即内部时钟CK_INT=72M
	HCSR04_TIM_APBxClock_Cmd(HCSR04_TIM_CLK,ENABLE);

/*--------------------时基结构体初始化-------------------------*/
	// 配置周期
	TIM_TimeBaseStructure.TIM_Period=HCSR04_TIM_ARR;								// 自动重装载寄存器的值，累计TIM_Period+1个频率后产生一个更新或者中断
	TIM_TimeBaseStructure.TIM_Prescaler= HCSR04_TIM_PSC;						// 驱动CNT计数器的时钟 = Fck_int/(psc+1)
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;						// 时钟分频因子 ，配置死区时间时需要用到
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;				// 计数器计数模式，设置为向上计数
	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;									// 重复计数器的值，没用到不用管
	TIM_TimeBaseInit(HCSR04_TIM, &TIM_TimeBaseStructure);						// 初始化定时器
	
	/*--------------------输入比较结构体初始化-------------------*/	
	TIM_ICInitStructure.TIM_Channel=HCSR04_TIM_ECHO_Channel;				//通道
	TIM_ICInitStructure.TIM_ICFilter=0x00;													//不滤波
	TIM_ICInitStructure.TIM_ICPolarity=TIM_ICPolarity_Rising;				//捕获模式，这里设置为上升沿捕获
	TIM_ICInitStructure.TIM_ICPrescaler=TIM_ICPSC_DIV1;	 						//配置输入分频,不分频 
	TIM_ICInitStructure.TIM_ICSelection=TIM_ICSelection_DirectTI; 	//映射到TI2上
	TIM_ICInit(HCSR04_TIM,&TIM_ICInitStructure);
	
	NVIC_InitStructure.NVIC_IRQChannel=HCSR04_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;					//抢占优先级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0;								//响应优先级
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_ClearITPendingBit(HCSR04_TIM, TIM_IT_Update|HCSR04_TIM_ECHO_IT_CCx); //清除中断标志位
	TIM_ITConfig(HCSR04_TIM,TIM_IT_Update|HCSR04_TIM_ECHO_IT_CCx,ENABLE);//中断位
	
//	TIM_Cmd(HCSR04_TIM,DISABLE);//关闭定时器计数
}

void HCSR04_Init()
{
	HCSR04_GPIO_Init();
	HCSR04_TIM_Init();
}

#define CLK_TIME 1.0/8000000.0

u8  HCSR04_ECHO_CAPTURE_STA=0;	//输入捕获状态
u16	HCSR04_ECHO_CAPTURE_VAL;		//输入捕获值
u8	Capture_Flag=0;							//捕获标志
u32 time_count;									//时间计数
double distance;								//距离

//HCSR04中断服务程序
void HCSR04_CC_IRQHandler(void)//中断溢出
{
	if((HCSR04_ECHO_CAPTURE_STA&0x80)==0)	//还未成功捕获	
		{
			if(TIM_GetITStatus(HCSR04_TIM,TIM_IT_Update) != RESET)	//判断定时器是否溢出
			{
				if(HCSR04_ECHO_CAPTURE_STA&0x40)	//已经捕获到高电平了
					{
						if((HCSR04_ECHO_CAPTURE_STA&0X3F)==0X3F)	//如果计数已经满了 直接停止
							{
								HCSR04_ECHO_CAPTURE_STA|=0x80;	//标记成功捕获了一次
								HCSR04_ECHO_CAPTURE_VAL=0XFFFF;
							}
						else HCSR04_ECHO_CAPTURE_STA++;	//如果计数没满，继续计数
					}
			}
		}
	if(TIM_GetITStatus(HCSR04_TIM,HCSR04_TIM_ECHO_IT_CCx) != RESET) //捕获x发生捕获事件
		{
			if(HCSR04_ECHO_CAPTURE_STA&0x40)	//捕获到一个下降沿 
				{	
					Capture_Flag=1;
					HCSR04_ECHO_CAPTURE_STA|=0x80;	//标记成功捕获到一次下降沿
					HCSR04_ECHO_CAPTURE_VAL=TIM_GetCapture2(HCSR04_TIM);	//读取捕获的值
					TIM_OC2PolarityConfig(HCSR04_TIM,TIM_ICPolarity_Rising);	//CC1P=0 设置为上升沿捕获
					}
			else  														//还未开始,第一次捕获上升沿
				{
					Capture_Flag=0;
					HCSR04_ECHO_CAPTURE_STA=0;			//清空
					HCSR04_ECHO_CAPTURE_VAL=0;
					HCSR04_ECHO_CAPTURE_STA|=0X40;	//标记为捕获了一次上升沿
					TIM_SetCounter(HCSR04_TIM,0);
					TIM_OC2PolarityConfig(HCSR04_TIM,TIM_ICPolarity_Falling);	//CC1P=1 设置为下降沿捕获
				}
		}
	TIM_ClearITPendingBit(HCSR04_TIM, TIM_IT_Update|HCSR04_TIM_ECHO_IT_CCx); //清除中断标志位
}


float sensor(void)	//传感器
{
	HCSR04_TRIG=1;		//拉高信号，作为触发信号
	delay_us(20);			//高电平信号超过10us
	HCSR04_TRIG=0;		//拉低信号
	
	while(GPIO_ReadInputDataBit(HCSR04_ECHO_PORT,HCSR04_ECHO_PIN)==RESET);//回响信号到来
	TIM_Cmd(HCSR04_TIM,ENABLE);//开启定时器计数
		
	while(GPIO_ReadInputDataBit(HCSR04_ECHO_PORT,HCSR04_ECHO_PIN)==SET);//回响信号消失
	TIM_Cmd(HCSR04_TIM,DISABLE);//关闭定时器计数
	
	if(Capture_Flag)
	{
		time_count=(HCSR04_ECHO_CAPTURE_STA&0x3f)*65536;
		time_count+=HCSR04_ECHO_CAPTURE_VAL;
		distance=time_count*CLK_TIME*340/2.0*100.0;//单位：cm
		Capture_Flag=0;
		
		HCSR04_ECHO_CAPTURE_STA=0;
		HCSR04_ECHO_CAPTURE_VAL=0;
		delay_ms(10);
	}
	return distance;
}

extern u16 a, b, c, d, speed;
float length_res[3];

void HCSR04(void)
{
	SG90_Front;			//0度
	speed=1500;	
	delay_ms(500);	//建议测量周期为60ms以上
	length_res[0]=sensor();
	delay_ms(10);
	
	if(length_res[0]>40.0000)			//如果前方距离大于20cm→前进
		{
			TB6612FNG_CarTurnfront(); a=b=c=d=speed; PWM_CarGo(a,b,c,d); delay_ms(300);	//前进
		}
	else
		if(length_res[0]<40.0000)		//如果前方距离小于20厘米→停车测左右距离
		{
			TB6612FNG_CarStop();	//停车
			
			SG90_Left_45;		//舵机左转45度测距
			delay_ms(500);		
			length_res[1] =sensor();	//把测量结果放进数组
			delay_ms(10);
		
			SG90_Right_45;	//舵机右转45度测距
			delay_ms(500);	
			length_res[2] =sensor();	//把测量结果放进数组
			delay_ms(10);
			
			SG90_Front;			//舵机摆正
			
			if(length_res[0]<30.0000)
				{
					SG90_Front; //舵机摆正
					delay_ms(500);
					length_res[0] =sensor();	//重复测前方的距离同时
					delay_ms(10);
					
					TB6612FNG_CarTurnback(); a=b=c=d=speed;	PWM_CarGo(a,b,c,d); delay_ms(300); //后退
				}
			if(length_res[1]<40.0000&&length_res[2]<40.0000&&length_res[1]>length_res[2])
				{
					SG90_Front; //舵机摆正
					delay_ms(500);
					length_res[0] =sensor();	//重复测前方的距离同时
					delay_ms(10);
					
					TB6612FNG_CarTurnback(); a=b=c=d=speed;	PWM_CarGo(a,b,c,d); delay_ms(200); //后退
					
					TB6612FNG_CarTurnleft(); a=b=speed-1000; c=d=speed+1200; PWM_CarGo(a,b,c,d); delay_ms(300); //左转
				}
			if(length_res[1]<40.0000&&length_res[2]<40.0000&&length_res[1]<length_res[2])
				{
					SG90_Front; //舵机摆正
					delay_ms(500);
					length_res[0] =sensor();	//重复测前方的距离同时
					delay_ms(10);
					
					TB6612FNG_CarTurnback(); a=b=c=d=speed; PWM_CarGo(a,b,c,d); delay_ms(200); //后退
					
					TB6612FNG_CarTurnright(); a=b=speed+1200; c=d=speed-1000; PWM_CarGo(a,b,c,d); delay_ms(300); //右转
				}
			if(length_res[1]>length_res[2])	//如果左边的距离大于右边的距离
				{
					SG90_Front; //舵机摆正
					delay_ms(500);
					length_res[0] =sensor();	//重复测前方的距离同时左转
					delay_ms(10);
					
					TB6612FNG_CarTurnleft();	a=b=speed-800; c=d=speed+1400; PWM_CarGo(a,b,c,d); delay_ms(300); //左转
					
					if(length_res[0]>35.0000)
					{	TB6612FNG_CarTurnfront(); a=b=c=d=speed;	PWM_CarGo(a,b,c,d); delay_ms(300); } //前进
				}
			else											    //如果右边的距离大于左边的距离
				{
					SG90_Front; //舵机摆正
					delay_ms(500);
					length_res[0] =sensor();  //重复测前方的距离同时右转
					delay_ms(10);
					
					TB6612FNG_CarTurnright(); a=b=speed+1400; c=d=speed-800; PWM_CarGo(a,b,c,d); delay_ms(300); //右转
					
					if(length_res[0]>35.0000)
					{	TB6612FNG_CarTurnfront(); a=b=c=d=speed; PWM_CarGo(a,b,c,d); delay_ms(300); } //前进
				}
		}
}
