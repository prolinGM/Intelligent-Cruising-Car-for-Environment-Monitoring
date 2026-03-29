#ifndef __TRACK_H
#define __TRACK_H

#include "stm32f10x.h"

/*-------------------------------------------------------------------------------
循迹模块检测电平
IO口：PB12 PB13 PB14 PB15 PA10 PA11 PA12 PA15
小车正放，从左到右依次为1 2 3 4 5 6 7 8
检测到黑线，则亮红灯，IO口检测到低电平

---------------------------------------------------------------------------------*/

//电平检测1
#define  TRACK1_GPIO_CLK   RCC_APB2Periph_GPIOB
#define  TRACK1_GPIO_PORT  GPIOB
#define  TRACK1_GPIO_PIN   GPIO_Pin_12
#define  TRACK1_level			 GPIO_ReadInputDataBit(TRACK1_GPIO_PORT,TRACK1_GPIO_PIN)

//电平检测2
#define  TRACK2_GPIO_CLK   RCC_APB2Periph_GPIOB
#define  TRACK2_GPIO_PORT  GPIOB
#define  TRACK2_GPIO_PIN   GPIO_Pin_13
#define  TRACK2_level			 GPIO_ReadInputDataBit(TRACK2_GPIO_PORT,TRACK2_GPIO_PIN)

//电平检测3
#define  TRACK3_GPIO_CLK   RCC_APB2Periph_GPIOB
#define  TRACK3_GPIO_PORT  GPIOB
#define  TRACK3_GPIO_PIN   GPIO_Pin_14
#define  TRACK3_level			 GPIO_ReadInputDataBit(TRACK3_GPIO_PORT,TRACK3_GPIO_PIN)

//电平检测4
#define  TRACK4_GPIO_CLK   RCC_APB2Periph_GPIOB
#define  TRACK4_GPIO_PORT  GPIOB
#define  TRACK4_GPIO_PIN   GPIO_Pin_15
#define  TRACK4_level			 GPIO_ReadInputDataBit(TRACK4_GPIO_PORT,TRACK4_GPIO_PIN)

//电平检测5
#define  TRACK5_GPIO_CLK   RCC_APB2Periph_GPIOA
#define  TRACK5_GPIO_PORT  GPIOA
#define  TRACK5_GPIO_PIN   GPIO_Pin_10
#define  TRACK5_level			 GPIO_ReadInputDataBit(TRACK5_GPIO_PORT,TRACK5_GPIO_PIN)

//电平检测6
#define  TRACK6_GPIO_CLK   RCC_APB2Periph_GPIOA
#define  TRACK6_GPIO_PORT  GPIOA
#define  TRACK6_GPIO_PIN   GPIO_Pin_11
#define  TRACK6_level			 GPIO_ReadInputDataBit(TRACK6_GPIO_PORT,TRACK6_GPIO_PIN)

//电平检测7
#define  TRACK7_GPIO_CLK   RCC_APB2Periph_GPIOA
#define  TRACK7_GPIO_PORT  GPIOA
#define  TRACK7_GPIO_PIN   GPIO_Pin_12
#define  TRACK7_level			 GPIO_ReadInputDataBit(TRACK7_GPIO_PORT,TRACK7_GPIO_PIN)

//电平检测8
#define  TRACK8_GPIO_CLK   RCC_APB2Periph_GPIOA
#define  TRACK8_GPIO_PORT  GPIOA
#define  TRACK8_GPIO_PIN   GPIO_Pin_15
#define  TRACK8_level			 GPIO_ReadInputDataBit(TRACK8_GPIO_PORT,TRACK8_GPIO_PIN)

/**************************** 函数声明 ****************************/

void Track(void);
void TRACK_GPIO_Init(void);
//void Track_Read(void);

#endif
