#include "sg90.h"
#include "hc_sr04.h"

//=============================================================================
//文件名称：sg90
//功能概要：舵机初始化
//参数说明：无
//函数返回：无
//=============================================================================

static void SG90_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	//开启定时器2，GPIOB
	RCC_APB2PeriphClockCmd(SG90_GPIO_CLK|SG90_GPIO_AFIO_CLK,ENABLE);
	
	//开启重映射
	GPIO_PinRemapConfig(SG90_GPIO_Remap,ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable , ENABLE); 
	//初始化A1
	GPIO_InitStruct.GPIO_Pin=SG90_PIN;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(SG90_PORT,&GPIO_InitStruct);
}

//SG90的定时器的初始化
static void SG90_TIM_Init(void)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
  TIM_OCInitTypeDef TIM_OCInitStructure;
//	NVIC_InitTypeDef NVIC_InitStructure;
	
	// 开启定时器时钟,即内部时钟CK_INT=72M
	SG90_TIM_APBxClock_Cmd(SG90_TIM_CLK,ENABLE);

/*--------------------时基结构体初始化-------------------------*/
	// 配置周期
	TIM_TimeBaseStructure.TIM_Period=SG90_TIM_ARR;								// 自动重装载寄存器的值，累计TIM_Period+1个频率后产生一个更新或者中断
	TIM_TimeBaseStructure.TIM_Prescaler= SG90_TIM_PSC;						// 驱动CNT计数器的时钟 = Fck_int/(psc+1)
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;					// 时钟分频因子 ，配置死区时间时需要用到
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;			// 计数器计数模式，设置为向上计数
	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;								// 重复计数器的值，没用到不用管
	TIM_TimeBaseInit(SG90_TIM, &TIM_TimeBaseStructure);						// 初始化定时器
	
	/*--------------------输出比较结构体初始化-------------------*/	
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;							// 配置为PWM模式：PWM模式，低于ARR有效
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;	// 比较输出使能：使能，输出需要PWM

	// 输出比较通道 2
	TIM_OCInitStructure.TIM_Pulse = 0;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;			// 输出通道电平极性配置：高	
	TIM_OC2Init(SG90_TIM, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(SG90_TIM, TIM_OCPreload_Enable); 				//使能TIM14在CCR1上的预装载寄存器

	// 使能计数器
	TIM_Cmd(SG90_TIM, ENABLE);
	
//	NVIC_InitStructure.NVIC_IRQChannel = SG90_IRQn; //TIM3中断
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; //先占优先级0级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3; //从优先级3级
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
//	NVIC_Init(&NVIC_InitStructure); //把上述数值写入对应寄存
}

void SG90_Init(void)
{
	SG90_GPIO_Init();
	SG90_TIM_Init();
}

////定时器2中断服务函数
//void TIM2_IRQHandler(void)
//{
//	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET) //溢出中断
//	{
//		HCSR04();
//	}
//	TIM_ClearITPendingBit(TIM2,TIM_IT_Update);  //清除中断标志位
//}
