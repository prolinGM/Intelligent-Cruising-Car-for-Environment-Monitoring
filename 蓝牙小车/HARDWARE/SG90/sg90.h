#ifndef __SG90_H
#define __SG90_H

#include "stm32f10x.h"

/*-------------------------------------------------------------------------------
SG90舵机	TIM2 PB3（CH2）

PWM：f=72M/(199*7199)=50Hz → 1s/50 = 20ms → T=20ms → 高电平+低电平=20ms
---------------------------------------------------------------------------------*/

/************ 通用定时器TIM参数定义，只限TIM2、3、4、5 ************/
// 注意：当使用不同的定时器的时候，对应的GPIO是不一样的

// 使用TIM2
#define  SG90_TIM_APBxClock_Cmd		RCC_APB1PeriphClockCmd
#define  SG90_TIM_CLK            	RCC_APB1Periph_TIM2
#define  SG90_TIM                	TIM2
#define  SG90_TIM_ARR            	199  		//重装载值
#define  SG90_TIM_PSC            	7199    //预分频
#define	 SG90_IRQn  							TIM2_IRQn
// TIM2 输出比较通道2(PB3复用，完全重映射)
#define  SG90_GPIO_CLK  			RCC_APB2Periph_GPIOB
#define  SG90_GPIO_AFIO_CLK		RCC_APB2Periph_AFIO
#define  SG90_PORT      			GPIOB
#define  SG90_PIN       			GPIO_Pin_3
#define  SG90_GPIO_Remap  		GPIO_FullRemap_TIM2
// 右转
#define SG90_Right_90 	TIM_SetCompare2(TIM2, 5)//0.5ms	19.5ms	-90度
#define SG90_Right_45 	TIM_SetCompare2(TIM2,10)//1.0ms	19ms		-45度
// 方向摆正
#define SG90_Front   		TIM_SetCompare2(TIM2,15)//1.5ms	18.5ms	0度
// 左转
#define SG90_Left_45 		TIM_SetCompare2(TIM2,20)//2.0ms	18ms		45度
#define SG90_Left_90 		TIM_SetCompare2(TIM2,25)//2.5ms	17.5ms	90度

/**************************** 函数声明 ****************************/

void SG90_Init(void);

#endif

