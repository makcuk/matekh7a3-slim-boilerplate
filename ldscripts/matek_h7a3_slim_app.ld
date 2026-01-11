/* App starts AFTER 32KB bootloader reserved area
   From hwdef: FLASH_RESERVE_START_KB 32  => 0x08000000 + 0x8000 = 0x08008000
*/

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08008000, LENGTH = 2048K - 32K
  RAM   (xrw) : ORIGIN = 0x24000000, LENGTH = 1024K
}

/* Keep it minimal; you can refine RAM regions (DTCM/ITCM/etc.) later */
INCLUDE "stm32h7xx.ld"