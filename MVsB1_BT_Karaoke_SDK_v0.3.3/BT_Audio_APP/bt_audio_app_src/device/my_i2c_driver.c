/**
 **************************************************************************************
 * @file   I2c_example.c
 * @brief   i2c
 * 
 * @author  messi
 * @version V1.0.0 	initial release
 * 
 * $Id$
 * $Created: 2017-10-29 17:31:10$
 *
 * &copy; Shanghai Mountain View Silicon Technology Co.,Ltd. All rights reserved.
 **************************************************************************************
 */

#include <stdio.h>
#include <string.h>
#include <nds32_intrinsic.h>
#include "gpio.h"
#include "uarts.h"
#include "uarts_interface.h"
#include "type.h"
#include "debug.h"
#include "timeout.h"
#include "clk.h"
#include "pwm.h"
#include "delay.h"
#include "rtc.h"
#include "watchdog.h"
#include "irqn.h"
#include "spi_flash.h"
#include "sys.h"
#include "remap.h"
#include "i2c.h"
#include "i2c_interface.h"
#include "chip_info.h"
#include "led.h"
#include "my_i2c_driver.h"

uint8_t SendBuf[DATA_LEN];
uint8_t RecvBuf[DATA_LEN];
uint8_t RX_OVER = 0;

__attribute__((section(".driver.isr")))
void I2C_Interrupt(void)
{
    static uint8_t RW_FLAG  = 0;
	static uint8_t RX_count = 0;
	static uint8_t TX_count = 0;
	if(I2C_IsAddressMatched())//判断该中断是否为地址匹配中断
	{
		 if(I2C_SlaveReadWriteGet())//判断读写标志
		 {
			I2C_IntEn(1);//写一下寄存器（这里定为写中断使能位）清除地址匹配标识，以防出现与地址一样的数据误触发地址匹配中断
            I2C_IntClr();//清除中断标志位
			RW_FLAG=1;
			I2C_SendStart();//配置为发送模式
			TX_count=0;
			I2C_SendByte(SendBuf[TX_count]);//发送第一个数据
		 }
         else
		 {
			I2C_IntEn(1);//写一下寄存器（这里定为写中断使能位）清除地址匹配标识，以防出现与地址一样的数据误触发地址匹配中断
            I2C_IntClr();//清除中断标志位
			I2C_ReceiveByte();//清空FIFO
			I2C_ReceiveStart();//配置为接收模式
			RX_count =0;
			RW_FLAG = 0;
		 }
	}
	else
	{//根据之前的读写标志来做出相应的处理
		if(RW_FLAG)
		{
			if(I2C_ReceiveAcknowledge())//判断是否收到ACK
			{
				TX_count++;
				I2C_SlaveReleaseI2C();//释放I2C总线
				I2C_ReceiveByte();//清空FIFO
			}
			else
			{
				TX_count++;
				I2C_SendByte(SendBuf[TX_count]);
			}
			I2C_IntClr();//清除中断标志位
		}
		else
		{
			RecvBuf[RX_count++] = I2C_ReceiveByte();
			if(RX_count == DATA_LEN)
			{
				RX_count = 0;
				RX_OVER=1;
			}
			I2C_IntClr();//清除中断标志位
		}
	}
}

uint8_t MasterSendExample(void)
{
    uint8_t i = 0;
    I2C_ErrorState ret;
    for(i=0;i<PACKET_LEN;i++)
    {
        SendBuf[i] = i;
    }
    //测试主机发送
    ret = I2C_MasterSendBuffer(PCI_ADDR,SendBuf, 10, 1000);
    return ret;
}

uint8_t MasterRecvExample(void)
{
    uint8_t i = 0;
    I2C_ErrorState ret;
    memset(RecvBuf, 0x00, PACKET_LEN);
    ret = I2C_MasterReceiveBuffer(PCI_ADDR, RecvBuf, PACKET_LEN, 5000);
    if(ret!=ERROR_OK)
    {
        DBG("**** Read from slave Err = [%d]...\n", ret);
    }
    else
    {
        for(i = 0; i < PACKET_LEN; i++)
        {
            if(RecvBuf[i] != i)
            {
                DBG("\n=============================================\n");
                DBG("%02X != %02X \r\n",RecvBuf[i], (uint8_t)i);
                DBG("\nErr\n");
                DBG("\n=============================================\n");
            }
            else
            {
                DBG("%02X is equal\n",RecvBuf[i]);
            }
        }
    }
}

void SlaveIntExample(void)
{
	uint32_t i;
    DBG("**** I2C_SLAVE test(int)...\n");
	DelayMs(1);
	I2C_Init(0x24,I2C_PORT_B4_B5, B1X_ADDR);//时钟分频/GPIO设置
	NVIC_EnableIRQ(I2C_InIRQn);
	I2C_IntEn(1);
	DelayMs(100);
	memset(RecvBuf, 0x00, DATA_LEN);
	for(i=0;i<PACKET_LEN;i++)
	{
		SendBuf[i] = i;
	}
}

/**
 * @brief   主函数
 * @return
 */
int i2c_init(void)
{
    WDG_Disable();
    GIE_ENABLE();
	//注意：需要将内部用到的I2C相关IO上拉，也可在硬件设计时加上拉电阻
	GPIO_RegOneBitSet(GPIO_B_PU, GPIO_INDEX4);
	GPIO_RegOneBitClear(GPIO_B_PD, GPIO_INDEX4);
	GPIO_RegOneBitSet(GPIO_B_PU, GPIO_INDEX5);
	GPIO_RegOneBitClear(GPIO_B_PD, GPIO_INDEX5);

	if(MASTER_SLAVE==1)
	{
        I2C_Init(0x28, I2C_PORT_B4_B5, B1X_ADDR);//时钟分频/GPIO设置
        DelayMs(100);
	}
	else
	{
		if(SLAVE_INT)
		{
			SlaveIntExample();
		}
		else
		{
			SlaveExample();
		}

	}
	return 0;
}


// AI生成代码
/*
// 先定义缓冲区和长度（示例值，根据你的实际需求改）
#define SEND_BUF_LEN 32
#define RECV_BUF_LEN 32
uint8_t SendBuf[SEND_BUF_LEN] = {0};
uint8_t RecvBuf[RECV_BUF_LEN] = {0};
#define DATA_LEN 16 // 单次通信的数据长度
uint8_t RX_OVER = 0;

__attribute__((section(".driver.isr")))
void I2C_Interrupt(void)
{
    static uint8_t RW_FLAG  = 0;
	static uint8_t RX_count = 0;
	static uint8_t TX_count = 0;
	
	if(I2C_IsAddressMatched())
	{
		 if(I2C_SlaveReadWriteGet())
		 {
			I2C_IntEn(1);
            I2C_IntClr();
			RW_FLAG=1;
			I2C_SendStart();
			TX_count=0;
			// 边界保护：防止数组越界
			if(TX_count < SEND_BUF_LEN)
			{
				I2C_SendByte(SendBuf[TX_count]);
			}
			else
			{
				I2C_SendByte(0xFF); // 越界时发默认值
			}
		 }
         else
		 {
			I2C_IntEn(1);
            I2C_IntClr();
			I2C_ReceiveByte();
			I2C_ReceiveStart();
			RX_count =0 ;
			RW_FLAG = 0;
		 }
	}
	else
	{
		I2C_IntClr();
		return;
	}
	
	// 地址匹配后的后续数据处理（补充完整逻辑）
	if(RW_FLAG)
	{
		if(I2C_ReceiveAcknowledge())
		{
			TX_count++;
			I2C_SlaveReleaseI2C();
			I2C_ReceiveByte();
		}
		else
		{
			TX_count++;
			// 边界保护
			if(TX_count < SEND_BUF_LEN)
			{
				I2C_SendByte(SendBuf[TX_count]);
			}
			else
			{
				I2C_SendByte(0xFF);
				TX_count = 0; // 重置计数，避免持续越界
			}
		}
		I2C_IntClr();
	}
	else
	{
		// 边界保护：防止接收缓冲区溢出
		if(RX_count < RECV_BUF_LEN)
		{
			RecvBuf[RX_count++] = I2C_ReceiveByte();
			if(RX_count == DATA_LEN)
			{
				RX_count = 0;
				RX_OVER=1;
			}
		}
		else
		{
			RX_count = 0; // 重置计数
			I2C_ReceiveByte(); // 清空数据，避免FIFO溢出
		}
		I2C_IntClr();
	}
}
*/





