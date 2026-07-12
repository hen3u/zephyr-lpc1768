 #ifndef ZEPHYR_SOC_NXP_LPC17XX_SOC_H_
 #define ZEPHYR_SOC_NXP_LPC17XX_SOC_H_
 
 #ifndef _ASMLANGUAGE
 #include <cmsis_core_m_defaults.h>
 #endif /* !_ASMLANGUAGE */
 
 /* LPC1768 Peripheral Base Addresses */
 #define LPC1768_APB0_BASE   0x40000000UL  /* 0x4000 0000 */
 #define LPC1768_APB1_BASE   0x40080000UL  /* 0x4008 0000 */
 #define LPC1768_AHB_BASE    0x20000000UL  /* 0x2000 0000 */
 
/* NXP UM10360 (LPC17xx user manual) Rev.2 — Chapter 2 (Memory map and peripheral addressing), Table 3:
 * - The LPC17xx GPIO block is mapped at absolute address 0x2009C000.
 * - LPC1768_AHB_BASE = 0x20000000 (AHB SRAM base)
 *   LPC1768_GPIO1_BASE is computed as the offset 0x9C000 from that base.
 * GPIO on this MCU is placed in the AHB/SRAM address region,
 * not in the AHB peripheral region (0x5000_0000) or APB regions.
 */
 #define LPC1768_AHB_BASE    0x20000000UL
 #define LPC1768_GPIO1_BASE  (LPC1768_AHB_BASE + 0x0009C000UL)
 
 #endif /* ZEPHYR_SOC_NXP_LPC17XX_SOC_H_ */