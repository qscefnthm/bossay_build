#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include "RFID_templetewatercard.h"
// #include "stm32l431xx.h"
// #include "stm32l4xx_it.h"
// #include "stm32l4xx_hal.h" 
// #include "osal.h" 
// #include "usart.h" 
#include "los_hwi.h" 
// #include "lcd.h"
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
const char act[24]={0x55,0x55,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF,0x03,0xFD,0xD4,0x14,0x01,0x17,0x00};
const char actok[15]={0x00,0x00,0xFF,0x00,0xFF,0x00,0x00,0x00,0xFF,0x02,0xFE,0xD5,0x15,0x16,0x00};
const char findcard[11]={0x00,0x00,0xFF,0x04,0xFC,0xD4,0x4A,0x01,0x00,0xE1,0x00};
char check[22]={0x00,0x00,0xFF,0x0F,0xF1,0xD4,0x40,0x01,0x60,0x07,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x90,0x1F,0x2A,0xA4,0x0D,0x00};
char writeblock6[28]={0x00,0x00,0xff,0x15,0xEB,0xD4,0x40,0x01,0xA0,0x06,0xD5,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x00};
const char readblock6[12]={0x00,0x00,0xFF,0x05,0xfb,0xD4,0x40,0x01,0x30,0x06,0xB5,0x00};
char UID[4];
char findcardback[50];
char recv_buf[50];
uint8_t recv;
int receiveok = 0;
int moneychange = 0;
int money;
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    /* 判断哪个引脚触发了中断 */
    switch(GPIO_Pin)
    {
        case GPIO_PIN_12:
        /* 处理GPIO2发生的中断 */
        //点亮LED
        moneychange = 1;
        break;
        case GPIO_PIN_13:
        /* 处理GPIO3发生的中断 */
        //熄灭LED
        moneychange = 2;
        break;
        default:
        break;
    }
}

void display()
{
    POINT_COLOR = RED;
    LCD_Clear(BLUE);
    for(int i = 0;i<3;i++)
    {
        Test_Show_CH_Font16(30+16*i,30,i); //显示16汉字
    }
    for(int i = 3;i<6;i++)
    {
        Test_Show_CH_Font16(30+16*(i-3),60,i); //显示16汉字
    }
    //Test_Show_CH_Font16(130,60,6); //显示16汉字
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart ->Instance == USART1)
    {
        printf("0x%02x ",recv);
        recv_buf[receiveok] = recv;       
        receiveok++;
        HAL_UART_Receive_IT(&huart1,&recv, 1);
    }
}
int rfid_activity()
{
    receiveok = 0;    
    printf("\nWaiting to activity PN532...\n");
    HAL_UART_Transmit(&huart1,(uint8_t*)act, 24,5000);
    osal_task_sleep(50);
    if(receiveok==15)
    {
        if(strncmp(actok,recv_buf,receiveok)==0)
        {
            printf("\nactivity PN532 ok\n");
            return 1;
        }
    }
    return 0;
}
int find_card()
{
    receiveok = 0;
    printf("Waiting to find card...\n");
    HAL_UART_Transmit(&huart1, (uint8_t*)findcard, 11,5000);
    osal_task_sleep(50);
    while(1)
    {
        if(receiveok > 10)
        {
            printf("\nfind card!\n");
            for(int i = 19;i<23;i++)
            {
                UID[i-19] = recv_buf[i];
            }
            for(int i = 0;i<4;i++)
            {
                int tempten = ((int)UID[i])/16;
                if(tempten<10&&tempten>=0)
                {
                    tempten=tempten+'0';
                }
                else
                {
                    tempten='A'-10+tempten;
                }
                int tempge = ((int)UID[i])%16;
                if(tempge<10&&tempge>=0)
                {
                    tempge=tempge+'0';
                }
                else
                {
                    tempge='A'-10+tempge;
                }
                LCD_ShowChar(80+i*30, 30, tempten, 16);
                LCD_ShowChar(90+i*30, 30, tempge, 16);
            }
            return 1;
        }
    }
}
int checkcard()
{    
    char sum = 0;
    for(int i=16;i<20;i++)
    {
        check[i] = UID[i-16];
    }
    for(int i=0;i<20;i++)
    {
        sum+=check[i];
    }
    check[20] = 0xFF-sum;
    for(int i=0;i<22;i++)
    {
        printf("0x%02x\n",check[i]);
    }
    receiveok = 0;
    printf("check card...\n");
    HAL_UART_Transmit(&huart1,(uint8_t*)check,22,5000); 
    osal_task_sleep(10);
    printf("check card back:\n");
    for(int i=0;i<receiveok;i++)
    {
        printf("0x%02x\n",recv_buf[i]);
    }
    if(recv_buf[12] == 0x41 && recv_buf[13] == 0x00)
    {
        printf("\ncheck ok\n");
        return 1;
    }
    else
    {
        return 0;
    }
}
int writeblock()
{
    receiveok = 0;
    HAL_UART_Transmit(&huart1,(uint8_t*)writeblock6,28,5000);
    osal_task_sleep(10);
    if(recv_buf[12] == 0x41 && recv_buf[13] == 0x00)
    {
        printf("\nwrite ok\n");
        return 1;
    }
    else
    {
        return 0;
    }
}
int readmoney()
{
    receiveok = 0;
    HAL_UART_Transmit(&huart1,(uint8_t*)readblock6,12,5000); 
    osal_task_sleep(10);
    if(recv_buf[12] == 0x41 && recv_buf[13] == 0x00)
    {
        printf("\nread ok\n");
        if(recv_buf[14]==0)
        {
           writeblock(); 
        }
        return recv_buf[14];
    }
    else
    {
        return 0;
    }
}
int changemoneydata()
{
    receiveok = 0;
    char mone;
    HAL_UART_Transmit(&huart1,(uint8_t*)readblock6,12,5000); 
    osal_task_sleep(10);
    if(recv_buf[12] == 0x41 && recv_buf[13] == 0x00)
    {
        printf("\nread ok\n");
        mone = recv_buf[14];
        if(mone==0)
        {
           writeblock(); 
        }
    }
    else
    {
        return 0;
    }
    if (moneychange==1)
    {
        moneychange = 0;
        receiveok = 0;
        writeblock6[10] = ++mone;
        char sum = 0;
        for(int i = 0;i<25;i++) 
        {
            sum += writeblock6[i];
        }
        writeblock6[26] = 0xFF-sum;
        HAL_UART_Transmit(&huart1,(uint8_t*)writeblock6,28,5000); 
        osal_task_sleep(10);
        if(recv_buf[12] == 0x41 && recv_buf[13] == 0x00)
        {
            printf("\nwrite ok\n");
            return 1;
        }
        else
        {
            return 0;
        }
    }
    if (moneychange==2)
    {
        moneychange = 0;
        receiveok = 0;
        writeblock6[10] = --mone;
        char sum = 0;
        for(int i = 0;i<25;i++) 
        {
            sum += writeblock6[i];
        }
        writeblock6[26] = 0xFF-sum;
        HAL_UART_Transmit(&huart1,(uint8_t*)writeblock6,28,5000); 
        osal_task_sleep(10);
        if(recv_buf[12] == 0x41 && recv_buf[13] == 0x00)
        {
            printf("\nwrite ok\n");
            return 1;
        }
        else
        {
            return 0;
        }
    }
    return mone;
}

int app_rfid_test()
{
    MX_USART1_UART_Init();
    LOS_HwiCreate(USART1_IRQn,0,0,USART1_IRQHandler,0);
    LOS_HwiCreate(EXTI15_10_IRQn, 2,0,EXTI15_10_IRQHandler,0);
    HAL_UART_Receive_IT(&huart1,&recv,1);
    display();
    while(1)
    {
        if(rfid_activity())
        {
            if(find_card())
            {
                if(checkcard())
                {
                    money = changemoneydata();
                    if(money)
                    {
                        printf("\nmoney is %d\n",money);
                        LCD_ShowNum(100,60,money,3,16);
                    }
                }
            }
        }
        osal_task_sleep(500);
    }
    return 1;
}

int standard_app_demo_main()
{
    osal_task_create("app_rfid_test",app_rfid_test,NULL,0x1000,NULL,10);
   //osal_task_create("app_lora_receive",app_lora_receive_task_entry,NULL,0x1000,NULL,2);
    return 0;
}