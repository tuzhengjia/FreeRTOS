#include "driver_sr04.h"


extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;

uint32_t distance_cm = 0;

//微秒延时
void Delay_us(uint16_t us)
{     
	uint16_t differ = 0xffff-us-5;				
	__HAL_TIM_SET_COUNTER(&htim3,differ);	//设定TIM3计数器起始值
	HAL_TIM_Base_Start(&htim3);		//启动定时器	
	
	while(differ < 0xffff-5)//判断
	{	
		differ = __HAL_TIM_GET_COUNTER(&htim3);		//查询计数器的计数值
	}
	HAL_TIM_Base_Stop(&htim3);//关闭定时器
}

void SR04_Trigger(void)
{
	Trig_ON;
	Delay_us(10);
	Trig_OFF;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	static int count = 0;
	
	if(GPIO_Pin == GPIO_PIN_6)
	{
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6))/*高电平*/
		{
				HAL_TIM_Base_Start(&htim4);                   // 启动定时器
				__HAL_TIM_SetCounter(&htim4, 0);							 //清空定时器的值			
		}
		else if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6) == 0)/*低电平*/
		{
				HAL_TIM_Base_Stop(&htim4);                   // 停止定时器
				count = __HAL_TIM_GetCounter(&htim4);				//获取当前计数值  (us)
				distance_cm = count * 340/2*0.000001*100;							
				count = 0;		
		}
	}
}

/*返回距离*/
uint32_t Get_Distance(void)
{
	return distance_cm;
}

