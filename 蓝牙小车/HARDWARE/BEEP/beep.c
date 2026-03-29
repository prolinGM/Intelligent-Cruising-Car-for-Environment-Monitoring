#include "beep.h"

/*-------------------------------------------------------------------------------
程序名称：BEEP_Init
程序描述：初始化BEEP相关端口，打开端口时钟，配置端口输出  
输入参数：无
返回参数：无
备    注：无
---------------------------------------------------------------------------------*/

void BEEP_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);//打开PB口时钟
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;//PB8引脚设置
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//端口模式，此为输出推挽模式
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;//端口速度
  GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化对应的端口
}
