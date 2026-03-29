#include "led.h"

/*-------------------------------------------------------------------------------
程序名称：LED_Init
程序描述：PB12  PB13  PB14  PC13
输入参数：无
返回参数：无
备    注：无
---------------------------------------------------------------------------------*/

void LED_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
  
//  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//打开PA PB口时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);//打开PA PB口时钟

//  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 ; //PA4 PA6引脚设置
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; //端口模式，此为输出推挽模式
//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; //端口速度
//  GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化对应的端口
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13; //PA4 PA6引脚设置
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; //端口模式，此为输出推挽模式
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; //端口速度
  GPIO_Init(GPIOC, &GPIO_InitStructure);//初始化对应的端口	
}
