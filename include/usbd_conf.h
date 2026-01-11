#pragma once

#include "stm32h7xx_hal.h"
#include "usbd_def.h"
#include <string.h>

#define USBD_MAX_NUM_INTERFACES     1U
#define USBD_MAX_NUM_CONFIGURATION  1U
#define USBD_MAX_STR_DESC_SIZ       0x100U
#define USBD_SUPPORT_USER_STRING    0U
#define USBD_SELF_POWERED           1U
#define USBD_DEBUG_LEVEL            0U

#define USBD_Delay                  HAL_Delay

void *USBD_static_malloc(uint32_t size);
void USBD_static_free(void *p);

#define USBD_malloc                 USBD_static_malloc
#define USBD_free                   USBD_static_free
#define USBD_memset                 memset
#define USBD_memcpy                 memcpy

#define DEVICE_FS                   0U
