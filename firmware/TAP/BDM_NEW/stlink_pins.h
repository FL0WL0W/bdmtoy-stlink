#ifndef BDMTOY_STLINK_PINS_H
#define BDMTOY_STLINK_PINS_H

/* Common STM32F103 ST-Link V2 clone. Check continuity on the actual PCB.
 * PA5 = SWCLK, PB14 = SWDIO, PB7 = SWIM, PB6 = reset.
 * SWIM is used exclusively as a target-to-probe input. */
#undef P_CLK
#undef P_TDI
#undef P_TDO
#undef P_Trst
#define P_CLK  0, 5
#define P_TDI  1, 14
#define P_TDO  1, 7
#define P_Trst 1, 6

#undef CLK_HI
#undef CLK_LO
#undef TDI_HI
#undef TDI_LO
#undef TDO_RD
#undef TDO_RDs
#undef RST_HI
#undef RST_LO
#define CLK_HI  (GPIOA->BSRR = GPIO_Pin_5)
#define CLK_LO  (GPIOA->BRR = GPIO_Pin_5)
#define TDI_HI  (GPIOB->BSRR = GPIO_Pin_14)
#define TDI_LO  (GPIOB->BRR = GPIO_Pin_14)
#define TDO_RDs (GPIOB->IDR & GPIO_Pin_7)
#define TDO_RD  (TDO_RDs ? 1u : 0u)
#define RST_HI  (GPIOB->BSRR = GPIO_Pin_6)
#define RST_LO  (GPIOB->BRR = GPIO_Pin_6)

#endif
