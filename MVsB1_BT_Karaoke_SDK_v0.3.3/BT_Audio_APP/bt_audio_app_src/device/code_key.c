/**
 **************************************************************************************
 * @file    code_key.c
 * @brief   
 *
 * @author  pi
 * @version V1.0.0
 *
 * $Created: 2018-01-18 15:30:47$
 *
 * @Copyright (C) 2018, Shanghai Mountain View Silicon Co.,Ltd. All rights reserved.
 **************************************************************************************
 */

#include <type.h>
#include "app_config.h"
#include "gpio.h"
#include "irqn.h"
#include "code_key.h"
//[XH]
#include "ctrlvars.h"


#ifdef CFG_RES_CODE_KEY_USE
#define CODE_KEY_P_BANK             (CFG_CODE_KEY_P_BANK)
#define CODE_KEY_P_PIN			    (CFG_CODE_KEY_P_PIN )
#define CODE_KEY_N_BANK			    (CFG_CODE_KEY_N_BANK)
#define CODE_KEY_N_PIN			    (CFG_CODE_KEY_N_PIN )

#define CODE_KEY_P_PIN_MASK         (1 << CODE_KEY_P_PIN)
#define CODE_KEY_P_IE               ((CODE_KEY_P_BANK - 'A') * 12 + GPIO_A_IE)
#define CODE_KEY_P_OE               ((CODE_KEY_P_BANK - 'A') * 12 + GPIO_A_OE)
#define CODE_KEY_P_PU               ((CODE_KEY_P_BANK - 'A') * 12 + GPIO_A_PU)
#define CODE_KEY_P_PD               ((CODE_KEY_P_BANK - 'A') * 12 + GPIO_A_PD)
#define CODE_KEY_P_IN               ((CODE_KEY_P_BANK - 'A') * 12 + GPIO_A_IN)
#define CODE_KEY_P_INT              ((CODE_KEY_P_BANK - 'A') *  5 + GPIO_A_INT)
#define CODE_KEY_N_PIN_MASK         (1 << CODE_KEY_N_PIN)
#define CODE_KEY_N_IE               ((CODE_KEY_N_BANK - 'A') * 12 + GPIO_A_IE)
#define CODE_KEY_N_OE               ((CODE_KEY_N_BANK - 'A') * 12 + GPIO_A_OE)
#define CODE_KEY_N_PU               ((CODE_KEY_N_BANK - 'A') * 12 + GPIO_A_PU)
#define CODE_KEY_N_PD               ((CODE_KEY_N_BANK - 'A') * 12 + GPIO_A_PD)
#define CODE_KEY_N_IN               ((CODE_KEY_N_BANK - 'A') * 12 + GPIO_A_IN)
#define CODE_KEY_N_INT              ((CODE_KEY_N_BANK - 'A') * 5  + GPIO_A_INT)

//clockwise rotation
//    ----|		   |--------|		 |-------------------
//A       |        |        |        |
//        |--------|        |--------|
//     -------|        |--------|		 |---------------
//B           |        |        |		 |
//            |--------|        |--------|
//counterclockwise rotation
//    --------|		   |--------|		 |---------------
//A           |		   |        |		 |
//            |--------|        |--------|
//     ---|        |--------|		 |-------------------
//B       |        |        |		 |
//        |--------|        |--------|

// Initialize coding key scan (GPIO) operation.
// Config interrupt at negative edge of signal-A
void CodeKeyInit(void)
{
	//DSP编码器P脚初始化
	GPIO_RegOneBitSet(CODE_KEY_P_IE, CODE_KEY_P_PIN_MASK);
	GPIO_RegOneBitClear(CODE_KEY_P_OE, CODE_KEY_P_PIN_MASK);
	GPIO_RegOneBitSet(CODE_KEY_P_PU, CODE_KEY_P_PIN_MASK);
	GPIO_RegOneBitClear(CODE_KEY_P_PD, CODE_KEY_P_PIN_MASK);
	//DSP编码器N脚初始化
    GPIO_RegOneBitSet(CODE_KEY_N_IE, CODE_KEY_N_PIN_MASK);
	GPIO_RegOneBitClear(CODE_KEY_N_OE, CODE_KEY_N_PIN_MASK);
	GPIO_RegOneBitSet(CODE_KEY_N_PU, CODE_KEY_N_PIN_MASK);
	GPIO_RegOneBitClear(CODE_KEY_N_PD, CODE_KEY_N_PIN_MASK);

	// //DSP编码器P脚初始化
	// GPIO_RegOneBitSet(CODE_KEY_DSP1_P_IE, CODE_KEY_DSP1_P_PIN_MASK);
	// GPIO_RegOneBitClear(CODE_KEY_DSP1_P_OE, CODE_KEY_DSP1_P_PIN_MASK);
	// GPIO_RegOneBitSet(CODE_KEY_DSP1_P_PU, CODE_KEY_DSP1_P_PIN_MASK);
	// GPIO_RegOneBitClear(CODE_KEY_DSP1_P_PD, CODE_KEY_DSP1_P_PIN_MASK);
	// //DSP编码器N脚初始化
    // GPIO_RegOneBitSet(CODE_KEY_DSP1_N_IE, CODE_KEY_DSP1_N_PIN_MASK);
	// GPIO_RegOneBitClear(CODE_KEY_DSP1_N_OE, CODE_KEY_DSP1_N_PIN_MASK);
	// GPIO_RegOneBitSet(CODE_KEY_DSP1_N_PU, CODE_KEY_DSP1_N_PIN_MASK);
	// GPIO_RegOneBitClear(CODE_KEY_DSP1_N_PD, CODE_KEY_DSP1_N_PIN_MASK);

	// //MP3编码器P脚初始化
	// GPIO_RegOneBitSet(CODE_KEY_MP3_P_IE, CODE_KEY_MP3_P_PIN_MASK);
	// GPIO_RegOneBitClear(CODE_KEY_MP3_P_OE, CODE_KEY_MP3_P_PIN_MASK);
	// GPIO_RegOneBitSet(CODE_KEY_MP3_P_PU, CODE_KEY_MP3_P_PIN_MASK);
	// GPIO_RegOneBitClear(CODE_KEY_MP3_P_PD, CODE_KEY_MP3_P_PIN_MASK);
	// //MP3编码器N脚初始化
    // GPIO_RegOneBitSet(CODE_KEY_MP3_N_IE, CODE_KEY_MP3_N_PIN_MASK);
	// GPIO_RegOneBitClear(CODE_KEY_MP3_N_OE, CODE_KEY_MP3_N_PIN_MASK);
	// GPIO_RegOneBitSet(CODE_KEY_MP3_N_PU, CODE_KEY_MP3_N_PIN_MASK);
	// GPIO_RegOneBitClear(CODE_KEY_MP3_N_PD, CODE_KEY_MP3_N_PIN_MASK);
}

// Key process, image key value to key event.
CodeKeyType CodeKeyScan(void)
{
	CodeKeyType CodeKey = CODE_KEY_NONE;
    
	if(gCtrlVars.CodeKey != CODE_KEY_NONE)
    {
        CodeKey = gCtrlVars.CodeKey;
        gCtrlVars.CodeKey = CODE_KEY_NONE;
    }

    return CodeKey;
}

#define REG_GPIO_A_IN   		        (0x40010000)
#define REG_GPIO_B_IN   		        (0x40010030)

/*************************************************** DSP的P脚 ***************************************************/
#if (CFG_CODE_KEY_P_BANK == 'A')
    #define CODE_KEY_P_IN_GET        ((*(volatile uint32_t *)(REG_GPIO_A_IN)) & CODE_KEY_P_PIN_MASK)
#elif (CFG_CODE_KEY_P_BANK == 'B')
    #define CODE_KEY_P_IN_GET        ((*(volatile uint32_t *)(REG_GPIO_B_IN)) & CODE_KEY_DSP_P_PIN_MASK)
#else
    #error "CFG_CODE_KEY_DSP_P_BANK Error!"
#endif

/*************************************************** DSP的N脚 ***************************************************/
#if (CFG_CODE_KEY_N_BANK == 'A')
    #define CODE_KEY_N_IN_GET        ((*(volatile uint32_t *)(REG_GPIO_A_IN)) & CODE_KEY_N_PIN_MASK)
#elif (CFG_CODE_KEY_N_BANK == 'B')
    #define CODE_KEY_N_IN_GET        ((*(volatile uint32_t *)(REG_GPIO_B_IN)) & CODE_KEY_DSP_N_PIN_MASK)
#else
    #error "CFG_CODE_KEY_DSP_N_BANK Error!"
#endif

void CodeKeyCheckInTimer(void)
{
	static uint32_t Pold = 0, Nold = 0; //定义了两个变量用来储蓄上一次调用此方法是编码开关两引脚的电平
	static uint8_t st1 = 0;             //定义了一个变量用来储蓄以前是否出现了两个引脚都为高电平的状态

	if((CODE_KEY_P_IN_GET && CODE_KEY_N_IN_GET))
    {
		st1 = 1;
	}

	if(st1)
    {
		if(((!CODE_KEY_P_IN_GET) && (!CODE_KEY_N_IN_GET)))
        {
			if(Nold)    //为高说明编码开关在向加大的方向转
		    {
				st1 = 0;
				gCtrlVars.CodeKey = CODE_KEY_FORWARD; 
			}
			if(Pold)    //为低说明编码开关在向减小的方向转
			{
				st1 = 0;
				gCtrlVars.CodeKey = CODE_KEY_BACKWARD; 
			}
		}
	}
	
	Pold = CODE_KEY_P_IN_GET;
	Nold = CODE_KEY_N_IN_GET;
}

#endif //CFG_RES_CODE_KEY_USE

// Coding key signal-A interrupt.
void GpioInterrupt(void)
{
	#if defined(CFG_APP_HDMIIN_MODE_EN)
	if(HDMI_HPD_INTFlagGet())
	{
		HDMI_HPD_INTFlagClear();
		Hdmi_Int_flag = 1;
	}
	#endif
    
    #ifdef CFG_RES_CODE_KEY_USE
    #endif //CFG_RES_CODE_KEY_USE
}
