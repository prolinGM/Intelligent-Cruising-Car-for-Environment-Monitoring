#ifndef __HCSR04_H
#define __HCSR04_H

#include "stm32f10x.h"
#include "sys.h"

/*-------------------------------------------------------------------------------
US015超声波测距	TIM1 PA8 PA9
---------------------------------------------------------------------------------*/

/************ 通用定时器TIM参数定义，只限TIM2、3、4、5 ************/
// 注意：当使用不同的定时器的时候，对应的GPIO是不一样的

// 使用TIM4
#define		HCSR04_TIM_APBxClock_Cmd	RCC_APB2PeriphClockCmd
#define		HCSR04_TIM_CLK            RCC_APB2Periph_TIM1
#define		HCSR04_TIM                TIM1
#define  	HCSR04_TIM_ARR            0xFFFF  //重装载值
#define  	HCSR04_TIM_PSC            8    		//预分频
#define		HCSR04_CC_IRQHandler			TIM1_CC_IRQHandler
#define		HCSR04_IRQn  							TIM1_CC_IRQn
// TIM4 TRIG触发信号
#define		HCSR04_TRIG_GPIO_CLK			RCC_APB2Periph_GPIOA
#define		HCSR04_TRIG_PORT       		GPIOA
#define		HCSR04_TRIG_PIN       		GPIO_Pin_8
#define		HCSR04_TRIG		       			PAout(8)
// TIM4 ECHO回响信号
#define		HCSR04_ECHO_GPIO_CLK   		RCC_APB2Periph_GPIOA
#define		HCSR04_ECHO_PORT       		GPIOA
#define		HCSR04_ECHO_PIN        		GPIO_Pin_9
#define		HCSR04_ECHO		       			PAout(9)
#define		HCSR04_TIM_ECHO_Channel 	TIM_Channel_2
#define		HCSR04_TIM_ECHO_IT_CCx   	TIM_IT_CC2


#define uint unsigned int
#define TRIG_Send PBout(8)
#define ECHO_Receive PBout(9)

/**************************** 函数声明 ****************************/

void HCSR04_Init(void);//超声波模块配置
float sensor(void);
void HCSR04(void);

#endif
