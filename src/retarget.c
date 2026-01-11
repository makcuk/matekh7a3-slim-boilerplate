#include "stm32h7xx_hal.h"
#include "periph_init.h"

int _write(int fd, char *buf, int len)
{
  if ((fd != 1) && (fd != 2))
    return -1;

  if (HAL_UART_Transmit(&huart1, (uint8_t *)buf, (uint16_t)len, 10) == HAL_OK)
    return len;

  return 0;
}
