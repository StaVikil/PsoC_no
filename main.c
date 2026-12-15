/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF your company.
 *
 * ========================================
*/
#include "project.h"

#define TIMER_PERIOD_TICKS   (1000u)   /* Варіант 1: Clock_1 = 1 МГц (тік = 1 мкс) → 1000 тіків = 1 мс */

volatile uint32_t isr_count = 0u;

/* Обробник переривання від таймера (Завдання 1) */
CY_ISR(Timer_ISR_Handler)
{
    Pin_ISR_Write((uint8)(1u - Pin_ISR_Read()));   /* інверсія піна P0.2 (toggle) */
    isr_count++;
    Timer_1_ClearInterrupt(Timer_1_INTR_MASK_TC);   /* обов'язкове очищення прапорця переривання */
}

/* Обробник переривання від фізичної кнопки P0.7 (Завдання 2) */
CY_ISR(Btn_ISR_Handler)
{
    Pin_LED_Write((uint8)(1u - Pin_LED_Read()));   /* вмикання/вимикання світлодіода по натиску */
    Pin_Btn_ClearInterrupt();                      /* обов'язкове очищення прапорця переривання піна */
}

int main(void)
{
    CyGlobalIntEnable;

    /* Ініціалізація та запуск таймера (Завдання 1) */
    Clock_1_Start();
    Timer_1_Start();
    Timer_1_WritePeriod(TIMER_PERIOD_TICKS);
    Timer_1_SetInterruptMode(Timer_1_INTR_MASK_TC);
    isr_Timer_StartEx(Timer_ISR_Handler);

    /* Запуск переривання від кнопки P0.7 (Завдання 2) */
    isr_Btn_StartEx(Btn_ISR_Handler);

    for (;;)
    {
        Pin_Main_Write(1u);
        CyDelay(3u);          /* Варіант 1: затримка 3 мс в основному циклі (пін P0.3) */
        Pin_Main_Write(0u);
        CyDelay(3u);
    }
}



/* [] END OF FILE */
