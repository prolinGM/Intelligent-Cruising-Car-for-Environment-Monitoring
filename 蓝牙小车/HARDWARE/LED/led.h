#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

//LED_REV 是电平取反（reverse:逆转）
////PB12
//#define LED3_OFF  GPIO_SetBits(GPIOB,GPIO_Pin_12)
//#define LED3_ON   GPIO_ResetBits(GPIOB,GPIO_Pin_12)
//#define LED3_REV  GPIO_WriteBit(GPIOB,GPIO_Pin_12,(BitAction)(1-(GPIO_ReadOutputDataBit(GPIOB,GPIO_Pin_12))))

////PB13
//#define LED1_OFF  GPIO_SetBits(GPIOB,GPIO_Pin_13)
//#define LED1_ON   GPIO_ResetBits(GPIOB,GPIO_Pin_13)
//#define LED1_REV  GPIO_WriteBit(GPIOB, GPIO_Pin_13,(BitAction)(1-(GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_13))))

////PB14
//#define LED2_OFF  GPIO_SetBits(GPIOB,GPIO_Pin_14)
//#define LED2_ON   GPIO_ResetBits(GPIOB,GPIO_Pin_14)
//#define LED2_REV  GPIO_WriteBit(GPIOB, GPIO_Pin_14,(BitAction)(1-(GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_14))))

//PC13
#define LED_Pilot_OFF  GPIO_SetBits(GPIOC,GPIO_Pin_13)
#define LED_Pilot_ON   GPIO_ResetBits(GPIOC,GPIO_Pin_13)
#define LED_Pilot_REV  GPIO_WriteBit(GPIOC, GPIO_Pin_13,(BitAction)(1-(GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_13))))

void LED_Init(void);

#endif
