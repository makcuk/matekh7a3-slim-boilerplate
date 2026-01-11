#include "stm32h7xx_hal.h"
#include "periph_init.h"
#include "usb_debug.h"

static volatile uint32_t usb_irq_ticks = 0;

void OTG_HS_IRQHandler(void)
{
  usb_irq_ticks++;
  HAL_PCD_IRQHandler(&hpcd_USB_OTG1_HS);
}

uint32_t usb_irq_count(void)
{
  return usb_irq_ticks;
}
