#include "timer.h"
#include "track.h"

/*-------------------------------------------------------------------------------
程序名称：TIM3_Int_Init
程序描述：定时器TIM3通用定时功能
输入参数：定时器重装值
返回参数：无
备    注：无
---------------------------------------------------------------------------------*/

void TIM3_Int_Init(u16 arr,u16 psc)//psc=7200
{
  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); //TIM3时钟使能

	TIM_TimeBaseStructure.TIM_Period = arr;  //重装值，
	TIM_TimeBaseStructure.TIM_Prescaler = psc; //分频系数，72M/7200=10KHz,其他依此类推
	TIM_TimeBaseStructure.TIM_ClockDivision = 0; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);     //把上述数值写入对应寄存器
 	
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn; //TIM3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3; //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure); //把上述数值写入对应寄存
	
  TIM_Cmd(TIM3,ENABLE);  //使能TIMx外设
}


////定时器3中断服务函数
//void TIM3_IRQHandler(void)
//{
//	if(TIM_GetITStatus(TIM3,TIM_IT_Update)==SET) //溢出中断
//	{
//		Track();
//	}
//	TIM_ClearITPendingBit(TIM3,TIM_IT_Update);  //清除中断标志位
//}
