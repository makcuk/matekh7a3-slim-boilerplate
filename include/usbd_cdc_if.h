#pragma once

#include "usbd_cdc.h"

#define APP_RX_DATA_SIZE  256U
#define APP_TX_DATA_SIZE  256U

extern USBD_CDC_ItfTypeDef USBD_Interface_fops_FS;

uint8_t CDC_Transmit_FS(uint8_t *buf, uint16_t len);
uint8_t usb_cdc_is_ready(void);
