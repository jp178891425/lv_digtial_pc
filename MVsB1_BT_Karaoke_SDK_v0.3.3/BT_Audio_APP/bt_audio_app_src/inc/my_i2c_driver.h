/*
 * @Author: wujunpeng
 * @Date: 2025-12-16 11:23:18
 * @LastEditors: Do not edit
 * @LastEditTime: 2026-06-11 17:36:01
 * @FilePath: \lv_digtial_pc\MVsB1_BT_Karaoke_SDK_v0.3.3\BT_Audio_APP\bt_audio_app_src\inc\my_i2c_driver.h
 */
#ifndef _MY_I2C_DRIVER_H_
#define _MY_I2C_DRIVER_H_

#include "type.h"

#define MASTER_SLAVE	0//0:SLAVE_MODE 1:MASTER_MODE
#define SLAVE_INT		1//0:no int  1：int

/*注意地址的更改：	B1X_ADDR为本机地址（无论主从）
					PCI_ADDR为外部对象地址（无论主从）
					在实际应用中请根据实际应用更改，将地址对应好
*/
//aux1地址：0x24
//aux2地址：0x25
//aux3地址：0x26
//aux4地址：0x27
#define B1X_ADDR		0x26
#define PCI_ADDR		0x25
#define REC_ADDR		0x21

#define PACKET_LEN		10
#define DATA_LEN		10

extern uint8_t SendBuf[DATA_LEN];
extern uint8_t RecvBuf[DATA_LEN];
extern uint8_t RX_OVER;

uint8_t MasterSendExample(void);
void SlaveIntExample(void);
int i2c_init(void);
uint8_t MasterRecvExample(void);
#endif