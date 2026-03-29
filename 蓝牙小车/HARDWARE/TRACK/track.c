#include "track.h"
#include "pwm.h"
#include "delay.h"
#include "tb6612fng.h"

//TRACK的IO口初始化
void TRACK_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(TRACK1_GPIO_CLK|TRACK2_GPIO_CLK|TRACK3_GPIO_CLK|TRACK4_GPIO_CLK|TRACK5_GPIO_CLK|TRACK6_GPIO_CLK|TRACK7_GPIO_CLK|TRACK8_GPIO_CLK,ENABLE);//时钟
	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//上拉输入
	
	//电平检测1
	GPIO_InitStructure.GPIO_Pin = TRACK1_GPIO_PIN;
	GPIO_Init(TRACK1_GPIO_PORT, &GPIO_InitStructure);
	//电平检测2
	GPIO_InitStructure.GPIO_Pin = TRACK2_GPIO_PIN;
	GPIO_Init(TRACK2_GPIO_PORT, &GPIO_InitStructure);
	//电平检测3
	GPIO_InitStructure.GPIO_Pin = TRACK3_GPIO_PIN;
	GPIO_Init(TRACK3_GPIO_PORT, &GPIO_InitStructure);
	//电平检测4
	GPIO_InitStructure.GPIO_Pin = TRACK4_GPIO_PIN;
	GPIO_Init(TRACK4_GPIO_PORT, &GPIO_InitStructure);
	//电平检测5
	GPIO_InitStructure.GPIO_Pin = TRACK5_GPIO_PIN;
	GPIO_Init(TRACK5_GPIO_PORT, &GPIO_InitStructure);
	//电平检测6
	GPIO_InitStructure.GPIO_Pin = TRACK6_GPIO_PIN;
	GPIO_Init(TRACK6_GPIO_PORT, &GPIO_InitStructure);
	//电平检测7
	GPIO_InitStructure.GPIO_Pin = TRACK7_GPIO_PIN;
	GPIO_Init(TRACK7_GPIO_PORT, &GPIO_InitStructure);
	//电平检测8
	GPIO_InitStructure.GPIO_Pin = TRACK8_GPIO_PIN;
	GPIO_Init(TRACK8_GPIO_PORT, &GPIO_InitStructure);
}


int Track_Date[8];
//读取循迹返回电平
void Track_Read()
{
	Track_Date[0]=TRACK1_level;
	Track_Date[1]=TRACK2_level;
	Track_Date[2]=TRACK3_level;
	Track_Date[3]=TRACK4_level;
	Track_Date[4]=TRACK5_level;
	Track_Date[5]=TRACK6_level;
	Track_Date[6]=TRACK7_level;
	Track_Date[7]=TRACK8_level;
}

extern u16 a, b, c, d, speed;
int trackleft=0,trackright=0,tracknum=0;
//占空比大于3600正转（顺时针）  占空比↑→速度↑，占空比小于3599反转（逆时针）  占空比↓→速度↑
//车左转车轮（电机）顺时针，车右转车轮（电机）逆时针
void Track(void)
{
//	Track_Read();
	a = b = c = d = speed ;
	TB6612FNG_CarTurnfront();	PWM_CarGo(a, b, c, d);

	trackleft=2-(TRACK1_level+TRACK2_level);
	trackright=2-(TRACK3_level+TRACK4_level);
	tracknum=trackleft+trackright;
	
	
	if(tracknum==0||((TRACK1_level==1&&TRACK3_level==1)||(TRACK2_level==1&&TRACK4_level==1)))//全黑/检测错误→停止
  {
		a = b = c = d = 1 ;
		TB6612FNG_CarStop();	PWM_CarGo(a, b, c, d);
    delay_ms(5);
  }
//	else
//{
//	if(trackleft<trackright)
//	{
//		a=b=speed+800; c=d=speed-800;
//		TB6612FNG_CarTurnright();	PWM_CarGo(a, b, c, d);
//		delay_ms(10);
//	}	
//	if(trackleft>trackright)
//		{
//			a=b=speed-800; c=d=speed+800;
//			TB6612FNG_CarTurnleft();	PWM_CarGo(a, b, c, d);
//			delay_ms(10);
//		}

//	if(trackright==4)//8→右大转
//	{
//		a=b=speed+4500; c=d=speed+4500;
//		TB6612FNG_CarClockwise();	PWM_CarGo(a, b, c, d);
//		delay_ms(50);
//	}		
//	if(trackleft==4)//1→左大转
//	{
//		a=b=speed+4500; c=d=speed+4500;
//		TB6612FNG_CarAnticlockwise();	PWM_CarGo(a, b, c, d);
//		delay_ms(50);
//	}

	
	if(TRACK1_level==1||TRACK4_level==1)//大转  1→左大转  8→右大转
  {
		if(TRACK4_level==1&&TRACK1_level!=1)//8→右大转
		{
			a=b=speed+4000; c=d=speed+4000;
			TB6612FNG_CarClockwise();	PWM_CarGo(a, b, c, d);
			delay_ms(10);
		}
		if(TRACK1_level==1&&TRACK4_level!=1)//1→左大转
		{
			a=b=speed+4000; c=d=speed+4000;
			TB6612FNG_CarAnticlockwise();	PWM_CarGo(a, b, c, d);
			delay_ms(10);
		}
  }
	
	else if(TRACK2_level==1||TRACK3_level==1)//中转  2→左中转  7→右中转
  {
		if(TRACK3_level==1&&TRACK2_level!=1)//7→右中转
		{
			a=b=speed+800; c=d=speed-800;
			TB6612FNG_CarTurnright();	PWM_CarGo(a, b, c, d);
			delay_ms(5);
		}		
		if(TRACK2_level==1&&TRACK3_level!=1)//2→左中转
		{
			a=b=speed-800; c=d=speed+800;
			TB6612FNG_CarTurnleft();	PWM_CarGo(a, b, c, d);
			delay_ms(5);
		}
  }
	
//  else if(TRACK3_level==0||TRACK6_level==0)//小转  3→左小转  6→右小转
//  {
//		if(TRACK6_level==0&&TRACK3_level!=0)//6→右小转
//		{
//			a=b=speed+400; c=d=speed-400;
//			TB6612FNG_CarTurnright();	PWM_CarGo(a, b, c, d);
//			delay_ms(10);
//		}
//		if(TRACK3_level==0&&TRACK6_level!=0)//3→左小转
//		{
//			a=b=speed-400; c=d=speed+400;
//			TB6612FNG_CarTurnleft();	PWM_CarGo(a, b, c, d);
//			delay_ms(10);
//		}
//  }
	
  if(tracknum==0)//全白→前进：6000
  {
		a = b = c = d = speed ;
		TB6612FNG_CarTurnfront();	PWM_CarGo(a, b, c, d);
    delay_ms(5);
  }
//}
}

