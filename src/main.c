#include "stm32h7xx_hal.h"
#include "periph_init.h"
#include "usb_device.h"
#include "usb_debug.h"
#include "usbd_cdc_if.h"
#include "usbd_def.h"
#include <string.h>
#include <stdio.h>

/* ---- Prototypes ---- */
void SystemClock_Config(void);
extern USBD_HandleTypeDef hUsbDeviceHS;

static void uart1_write(const char *s)
{
  if (s == NULL)
    return;
  (void)HAL_UART_Transmit(&huart1, (uint8_t *)s, (uint16_t)strlen(s), 100);
}

static void console_write(const char *s)
{
  if (s == NULL)
    return;
  uart1_write(s);
  if (usb_cdc_is_ready())
    (void)CDC_Transmit_FS((uint8_t *)s, (uint16_t)strlen(s));
}

static void usb_force_state(void)
{
  *(__IO uint32_t *)((uint32_t)USB_OTG_HS + USB_OTG_PCGCCTL_BASE) = 0;
  USB_OTG_HS->GUSBCFG |= (USB_OTG_GUSBCFG_PHYSEL | USB_OTG_GUSBCFG_FDMOD);
  USB_OTG_HS->GCCFG |= USB_OTG_GCCFG_PWRDWN;
}

static void busy_delay(volatile uint32_t cycles)
{
  while (cycles--)
    __NOP();
}

int main(void)
{
#if !defined(STM32H7A3xx)
#error "STM32H7A3xx is NOT defined! Check platformio.ini"
#endif

  /* Force VTOR to Flash Origin */
  SCB->VTOR = 0x08000000;

  /* Enable caches early (important on H7) */
  SCB_EnableICache();
  /* Leave DCache off to avoid USB cache coherency issues. */

  HAL_Init();

  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_USART1_UART_Init();

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = GPIO_PIN_13 | GPIO_PIN_14;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_14, GPIO_PIN_RESET);

  MX_USB_DEVICE_Init();
  HAL_PCD_DevDisconnect(&hpcd_USB_OTG1_HS);
  HAL_Delay(100);
  HAL_PCD_DevConnect(&hpcd_USB_OTG1_HS);
  usb_force_state();

  console_write("UART1/USB console up\r\n");

  while (1)
  {
    static uint32_t last_log = 0;
    static uint32_t last_blink = 0;
    uint32_t now = HAL_GetTick();

    /* Heartbeat: Green LED (PA13) */
    if (__HAL_RCC_USB1_OTG_HS_IS_CLK_ENABLED())
    {
      /* Clock Enabled: Double Blink Green */
      if ((now - last_blink) >= 1000U)
      {
         HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, GPIO_PIN_SET);
         HAL_Delay(50);
         HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, GPIO_PIN_RESET);
         HAL_Delay(100);
         HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, GPIO_PIN_SET);
         HAL_Delay(50);
         HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, GPIO_PIN_RESET);
         last_blink = now;
      }
    }
    else
    {
      /* Clock Disabled: Fast Blink Blue (Panic) */
      if ((now - last_blink) >= 100U)
      {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_14);
        last_blink = now;
      }
    }

    if ((now - last_log) >= 1000U)
    {
      char msg[96];
      float vbat = read_vbat_volts();
      uint32_t vbat_mv = (uint32_t)(vbat * 1000.0f);
      snprintf(msg, sizeof(msg), "HB vbat=%lumV tick=%lu\r\n",
               (unsigned long)vbat_mv,
               (unsigned long)now);
      console_write(msg);
      last_log = now;
    }
  }
}

/* Simple error trap */
void Error_Handler(void)
{
  __disable_irq();
  uart1_write("Error_Handler\r\n");
  __HAL_RCC_GPIOA_CLK_ENABLE();
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, GPIO_PIN_SET);
  while (1)
  {
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_15);
    busy_delay(5000000U);
  }
}

/* Needed by some HAL builds */
void SysTick_Handler(void)
{
  HAL_IncTick();
}
