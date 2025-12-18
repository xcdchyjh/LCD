#include "stm32f10x.h"

// 函数声明
void GPIO_Configuration(void);
void TIM_Configuration(void);
void NVIC_Configuration(void);
void LED_On(uint16_t pin);
void LED_Off(uint16_t pin);
void LED_Toggle(uint16_t pin);
void TIM3_IRQHandler(void);


volatile uint16_t real_world_ms_counter = 0;

volatile uint8_t clock_seconds = 0;        // 时钟的秒
volatile uint8_t clock_minutes = 0;        // 时钟的分
volatile uint8_t clock_hours = 0;          // 时钟的时

volatile uint8_t minute_elapsed_flag = 0; // 分钟到达标志
volatile uint8_t hour_elapsed_flag = 0;   // 小时到达标志

int main(void)
{
    GPIO_Configuration();
    TIM_Configuration();
    NVIC_Configuration();

    TIM_Cmd(TIM3, ENABLE);

    while (1)
    {
        if (minute_elapsed_flag)
        {
            LED_On(GPIO_Pin_1); // 点亮分针LED
            minute_elapsed_flag = 0;
        }
        
        if (hour_elapsed_flag)
        {
            LED_On(GPIO_Pin_0); // 点亮时针LED
            hour_elapsed_flag = 0;
        }
    }
}

void GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    LED_Off(GPIO_Pin_0);
    LED_Off(GPIO_Pin_1);
    LED_Off(GPIO_Pin_2);
}


 
void TIM_Configuration(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

   
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1;
    TIM_TimeBaseStructure.TIM_Prescaler = 72 - 1;
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
}

void NVIC_Configuration(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

void LED_On(uint16_t pin) { GPIO_SetBits(GPIOA, pin); }
void LED_Off(uint16_t pin) { GPIO_ResetBits(GPIOA, pin); }
void LED_Toggle(uint16_t pin)
{
    GPIO_WriteBit(GPIOA, pin, (BitAction)(1 - GPIO_ReadOutputDataBit(GPIOA, pin)));
}


void TIM3_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
    {
     
        real_world_ms_counter++;

       
        if (real_world_ms_counter >= 10)//1秒为现实10毫秒
        {
            real_world_ms_counter = 0; 
            
            
            clock_seconds++;
            LED_Toggle(GPIO_Pin_2);

           
            if (clock_seconds >= 60)
            {
                clock_seconds = 0;
                clock_minutes++;
                minute_elapsed_flag = 1; 

                
                if (clock_minutes >= 60)
                {
                    clock_minutes = 0;
                    clock_hours++;
                    hour_elapsed_flag = 1; 
                    
                    
                }
            }
        }

        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
}

