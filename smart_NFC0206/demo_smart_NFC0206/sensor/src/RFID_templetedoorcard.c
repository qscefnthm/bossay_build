#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
// #include "stm32l431xx.h"
// #include "stm32l4xx_it.h"
// #include "stm32l4xx_hal.h" 
// #include "osal.h" 
// #include "usart.h" 
#include "los_hwi.h" 
// #include "lcd.h"
#include "quadspi.h"
#include "RFID_templetedoorcard.h"
#include "flash.h"
#include "tim.h"
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
#define BACK_COLOR BLUE
const char act[24]={0x55,0x55,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF,0x03,0xFD,0xD4,0x14,0x01,0x17,0x00};
const char actok[15]={0x00,0x00,0xFF,0x00,0xFF,0x00,0x00,0x00,0xFF,0x02,0xFE,0xD5,0x15,0x16,0x00};
const char findcard[11]={0x00,0x00,0xFF,0x04,0xFC,0xD4,0x4A,0x01,0x00,0xE1,0x00};
char check[22]={0x00,0x00,0xFF,0x0F,0xF1,0xD4,0x40,0x01,0x60,0x07,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x90,0x1F,0x2A,0xA4,0x0D,0x00};
char writeblock6[28]={0x00,0x00,0xff,0x15,0xEB,0xD4,0x40,0x01,0xA0,0x06,0xD5,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x00};
char writeblock5[28]={0x00,0x00,0xff,0x15,0xEB,0xD4,0x40,0x01,0xA0,0x05,0xD5,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x70,0x00};
const char readblock6[12]={0x00,0x00,0xFF,0x05,0xfb,0xD4,0x40,0x01,0x30,0x06,0xB5,0x00};
const char readblock5[12]={0x00,0x00,0xFF,0x05,0xfb,0xD4,0x40,0x01,0x30,0x05,0xB6,0x00};
char UID[4];
char findcardback[50];
char recv_buf[50];
uint8_t recv;
int receiveok = 0;
int writecard = 0;
char *studentid;
int judgehavepeople = 1;
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    /* 判断哪个引脚触发了中断 */
    switch(GPIO_Pin)
    {
        case GPIO_PIN_12:
        /* 处理GPIO2发生的中断 */
        writecard = 1;
        break;
        case GPIO_PIN_13:
        /* 处理GPIO3发生的中断 */
        writecard = 2;
        break;
        default:
        break;
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* tim_BaseHandle)
{
    if(tim_BaseHandle->Instance == htim2.Instance)  //123关 456灯电机蜂鸣器开 789关
    {
        HAL_GPIO_WritePin(MOTOR_GPIO_Port, MOTOR_Pin, GPIO_PIN_RESET); //关灯
        HAL_TIM_Base_Stop_IT(&htim2);    
    }
}

int writew25q64(char *studentid)
{
    uint32_t  pp;
    uint32_t  address;
    uint8_t ppaddress[10];
    uint8_t nextaddress[8];
    uint8_t count;
    uint8_t temp[18];
    for(pp=(4096*13)+8; pp<(4096*20); pp+=18)
    {
        W25QXX_Read(temp, pp, 18);
        for(count=0;count<18;count++)
        {
            if(temp[count]!=0xFF)
            {
                break;
            }
            if(count==17)
            {
                snprintf((char *)ppaddress, 11, studentid);
                W25QXX_Page_Program(ppaddress, pp, 10);
                break;
            }
        }
        if(count==17) break;
    }
    W25QXX_Read((uint8_t*)nextaddress, (4096*13), 8);
    while(1)
    {
        if(nextaddress[0]==0xFF && nextaddress[1]==0xFF && nextaddress[2]==0xFF && nextaddress[3]==0xFF
        && nextaddress[4]==0xFF && nextaddress[5]==0xFF && nextaddress[6]==0xFF && nextaddress[7]==0xFF)
        {
                uint8_t temp1 = pp;
                uint8_t temp2 = pp>>8;
                uint8_t temp3 = pp>>16;
                uint8_t temp4 = pp>>24;
                W25QXX_Page_Program(&temp1, address+17, 1);
                W25QXX_Page_Program(&temp2, address+16, 1);
                W25QXX_Page_Program(&temp3, address+15, 1);
                W25QXX_Page_Program(&temp4, address+14, 1);
                W25QXX_Page_Program((uint8_t *)"\0\0\0\0", address+10, 4);
                return 1;
        }
        else
        {
            address = nextaddress[7] + 256 * nextaddress[6] + 65535 * nextaddress[5];
            W25QXX_Read((uint8_t*)nextaddress, address+10, 8);
        }
    }
}

void display()
{
    POINT_COLOR = RED;
    for(int i = 0;i<3;i++)
    {
        Test_Show_CH_Font16(30+16*i,30,i); //显示16汉字
    }
    for(int i = 7;i<10;i++)
    {
        Test_Show_CH_Font16(30+16*(i-7),60,i); //显示16汉字
    }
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
    while(receiveok==15);
    osal_task_sleep(10);
    if(strncmp(actok,recv_buf,receiveok)==0)
    {
        HAL_UART_Transmit(&huart1,(uint8_t*)actok, 15,5000);
        printf("\nactivity PN532 ok\n");
        return 1;
    }
    else
    {
        printf("\nactivity PN532 failed\n");
        return 0;
    }
}
int find_card()
{
    receiveok = 0;
    printf("Waiting to find card...\n");
    HAL_UART_Transmit(&huart1, (uint8_t*)findcard, 11,5000);
    while(1)
    {
        osal_task_sleep(10);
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
    char sum;
    for(int i=16;i<20;i++)
    {
        check[i] = UID[i-16];
    }
    for(int i=0;i<20;i++)
    {
        sum+=check[i];
    }
    check[20] = 0xFF-sum;
    for(int i=0;i<26;i++)
    {
        printf("0x%02x\n",check[i]);
    }
    receiveok = 0;
    printf("check card...\n");
    HAL_UART_Transmit(&huart1,(uint8_t*)check,22,5000); 
    osal_task_sleep(30);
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
    char sum;
    receiveok = 0;
    for(int i = 0; i < 10;i++)
    {
        writeblock5[10+i] = *(studentnum+i);
    }
    for(int i=0;i<26;i++)
    {
        sum+=writeblock5[i];
    }
    writeblock5[26] = 0xFF-sum;
    printf("this is card student message:\n");
    for(int i=0;i<28;i++)
    {
        printf("0x%02x\n",writeblock5[i]);
    }
    memset(recv_buf,0,28);
    HAL_UART_Transmit(&huart1,(uint8_t*)writeblock5,28,5000);
    osal_task_sleep(30);
    if(recv_buf[12] == 0x41 && recv_buf[13] == 0x00)
    {
        printf("\nwrite student id ok\n");
        return 1;
    }
    else
    {
        return 0;
    }
}
char *readstudentid()
{
    receiveok = 0;
    studentid = (char *)malloc(sizeof(char)*10);
    memset(recv_buf,0,50);
    HAL_UART_Transmit(&huart1,(uint8_t*)readblock5,12,5000); 
    osal_task_sleep(30);
    if(recv_buf[12] == 0x41 && recv_buf[13] == 0x00)
    {
        printf("\nread ok\n");
        for(int i = 0;i<32;i++)
        {
            printf("0x%02x\n",recv_buf[i]);
        }
        for(int i=14;i<25;i++)
        {
            *(studentid+(i-14)) = recv_buf[i];
        }
        return studentid;
    }
    else
    {
        return NULL;
    }
}

int findstuid(char *studentid)
{
    uint8_t temp[8] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};
    uint8_t studentidtemp[10];
    uint8_t readstudentidtemp[18] = {0};
    uint8_t *studentidd;
    studentidd  = (uint8_t*)(malloc(sizeof(char)*10));
    uint32_t address = ((4096*13)+8);
    temp[7] = address;
    temp[6] = address>>8;
    temp[5] = address>>16;
    temp[4] = address>>24;
    for(int i = 0;i<4;i++)
    {
        temp[i] = 0x00;
    }

/*完成擦除卡数据并写入头文件数据功能**********************/
    // for(int i = 13;i<20;i++)
    // {
    //     W25QXX_Erase_Sector(i);
    // }
    // W25QXX_Page_Program(temp, (4096*13), 8);
    // snprintf(studentidtemp,11,studentnum);
    // W25QXX_Page_Program(studentidtemp, (4096*13)+8, 10);
/******************************************************/

  //  W25QXX_Read((uint8_t*)readstudentidtemp, (4096*13), 18);
    W25QXX_Read((uint8_t*)temp, (4096*13), 8);
    for(int i=0;i<8;i++)
    {
        if(temp[i]!=0xFF)
        {
            address = temp[7] + 256 * temp[6] + 65535 * temp[5];
            W25QXX_Read((uint8_t*)studentidd, address, 10);
            while(strcmp((const char *)studentidd,(const char *)studentid))     //没找到
            {
                W25QXX_Read((uint8_t*)temp, address+10, 8);  //读尾后地址
                if(temp[0] == 0xFF && temp[1] == 0xFF && temp[2] == 0xFF && temp[3] == 0xFF
                && temp[4] == 0xFF && temp[5] == 0xFF && temp[6] == 0xFF && temp[7] == 0xFF)
                {
                        free(studentidd);   
                        return 0;   
                }
                else
                {
                    uint32_t address = temp[7] + 256 * temp[6] + 65535 * temp[5];  
                    W25QXX_Read((uint8_t*)studentidd, address, 10);
                    free(studentidd);   
                    return 1;
                }
            }
        }
    }
}
int app_rfid_test()
{    
    MX_USART1_UART_Init();
    MX_TIM2_Init();    
    LOS_HwiCreate(TIM2_IRQn, 0,0,TIM2_IRQHandler,0);	//创建中断	
    LOS_HwiCreate(USART1_IRQn,0,0,USART1_IRQHandler,0);
    LOS_HwiCreate(EXTI15_10_IRQn, 2,0,EXTI15_10_IRQHandler,0);
    HAL_UART_Receive_IT(&huart1,&recv,1);
    MX_QUADSPI_Init();
    display();
    while(1)
    {
        LCD_Fill(0, 130, 240, 240, BLUE);
        rfid_activity(); 
        if(find_card())
        {
            if(checkcard())
            {
                if((studentid=readstudentid())!=NULL)
                {
                    LCD_ShowString(100,60,110,16,16,studentid);
                }
                if(writecard == 1  && judgehavepeople == 0)
                {
                    writew25q64(studentid);
                    printf("the student id is %s",studentid);
                    writecard = 0;
                }
                if(writecard == 2)
                {
                    printf("save student id");
                    writeblock();
                    if((studentid=readstudentid())!=NULL)
                    {
                        LCD_ShowString(100,60,110,16,16,studentid);	
                        free(studentid);
                    }
                    writecard = 0;
                }

            }
        }
        if(findstuid(studentid))
        {
            printf("find people message\n\r");
            LCD_Fill(0, 130, 240, 240, BLUE);
            for(int i=10;i<12;i++)
            {
                Test_Show_CH_Font16(30+16*i,150,i); //请进
            }
            HAL_GPIO_WritePin(MOTOR_GPIO_Port, MOTOR_Pin, GPIO_PIN_SET); 
            HAL_TIM_Base_Start_IT(&htim2);
            judgehavepeople = 1;
        }
        else
        {
            printf("no this people message\n\r");
            LCD_Fill(0, 130, 240, 240, BLUE);
            for(int i=12;i<17;i++)
            {
                Test_Show_CH_Font16(30+16*(i-12),150,i); // 没这个人
            }
            judgehavepeople = 0;
        }
        osal_task_sleep(300);       
    }
    return 1;
}

int standard_app_demo_main()
{
    osal_task_create("app_rfid_test",app_rfid_test,NULL,0x1000,NULL,10);
   //osal_task_create("app_lora_receive",app_lora_receive_task_entry,NULL,0x1000,NULL,2);
    return 0;
}