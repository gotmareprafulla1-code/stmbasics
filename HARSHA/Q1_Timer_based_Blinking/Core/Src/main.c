#include "stm32f4xx.h"

#define I2C_ADDRESS 0x50
#define BUTTON_PIN GPIO_Pin_0
#define LED_PINS {GPIO_Pin_12, GPIO_Pin_13, GPIO_Pin_14, GPIO_Pin_15}

void GPIO_Config(void);
void I2C_Config(void);
uint8_t Button_Read(void);
void Send_LEDS_State(uint8_t leds_state);

int main(void)
{
    uint8_t leds_state = 0;

    GPIO_Config();
    I2C_Config();

    while (1)
    {
        if (Button_Read())
        {
            leds_state++;
            if (leds_state > 15) leds_state = 0;
            Send_LEDS_State(leds_state);
            while (Button_Read());  // Wait until button is released
        }
    }
}

void GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOD,
ENABLE);

    GPIO_InitStructure.GPIO_Pin = BUTTON_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    for (uint8_t i = 0; i < sizeof(LED_PINS) / sizeof(GPIO_Pin_TypeDef);
i++)
    {
        GPIO_InitStructure.GPIO_Pin = LED_PINS[i];
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
        GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
        GPIO_Init(GPIOD, &GPIO_InitStructure);
    }
}

void I2C_Config(void)
{
    I2C_InitTypeDef I2C_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = I2C_ADDRESS;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress =
I2C_AcknowledgedAddress_7bit;
    I2C_InitStructure.I2C_ClockSpeed = 100000;
    I2C_Init(I2C1, &I2C_InitStructure);

    I2C_Cmd(I2C1, ENABLE);
}

uint8_t Button_Read(void)
{
    return !(GPIO_ReadInputDataBit(GPIOA, BUTTON_PIN));
}

void Send_LEDS_State(uint8_t leds_state)
{
    uint8_t data[1] = {leds_state};

    I2C_GenerateSTART(I2C1, ENABLE);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(I2C1, I2C_ADDRESS, I2C_Direction_Transmitter);
    while (!I2C_CheckEvent(I2C1,
I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    for (uint8_t i = 0; i < sizeof(data); i++)
    {
        I2C_SendData(I2C1, data[i]);
        while (!I2C_CheckEvent(I2C1,
I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    }

    I2C_GenerateSTOP(I2C1, ENABLE);
}
