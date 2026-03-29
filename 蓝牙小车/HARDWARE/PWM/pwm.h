#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h"

/*-------------------------------------------------------------------------------
IO口：PB6 PB7 PB8 PB9

PWM频率确定：f= 72M/((ARR+1)*(PSC+1)) Hz

---------------------------------------------------------------------------------*/

/************ 通用定时器TIM参数定义，只限TIM2、3、4、5 ************/
// 注意：当使用不同的定时器的时候，对应的GPIO是不一样的

// 使用TIM4
#define		PWM_TIM_APBxClock_Cmd  RCC_APB1PeriphClockCmd
#define		PWM_TIM_CLK            RCC_APB1Periph_TIM4
#define		PWM_TIM                TIM4
#define		PWM_TIM_ARR            7199  //重装载值
#define		PWM_TIM_PSC            0     //预分频
// TIM4 输出比较通道1：电机4
#define		PWM_TIM_CH1_GPIO_CLK   RCC_APB2Periph_GPIOB
#define		PWM_TIM_CH1_PORT       GPIOB
#define		PWM_TIM_CH1_PIN        GPIO_Pin_6

// TIM4 输出比较通道2：电机3
#define		PWM_TIM_CH2_GPIO_CLK   RCC_APB2Periph_GPIOB
#define		PWM_TIM_CH2_PORT       GPIOB
#define		PWM_TIM_CH2_PIN        GPIO_Pin_7

// TIM4 输出比较通道3：电机2
#define		PWM_TIM_CH3_GPIO_CLK   RCC_APB2Periph_GPIOB
#define		PWM_TIM_CH3_PORT       GPIOB
#define		PWM_TIM_CH3_PIN        GPIO_Pin_8

// TIM4 输出比较通道4：电机1
#define		PWM_TIM_CH4_GPIO_CLK   RCC_APB2Periph_GPIOB
#define		PWM_TIM_CH4_PORT       GPIOB
#define		PWM_TIM_CH4_PIN        GPIO_Pin_9

/**************************** 函数声明 ****************************/

void PWM_Init(void);												//PWM初始化
void PWM_CarGo(u16 motor1,u16 motor2,u16 motor3,u16 motor4);		//小车走

#endif
