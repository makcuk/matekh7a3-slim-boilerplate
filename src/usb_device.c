#include "usb_device.h"
#include "usbd_core.h"
#include "usbd_desc.h"
#include "usbd_cdc.h"
#include "usbd_cdc_if.h"

USBD_HandleTypeDef hUsbDeviceHS;

extern void Error_Handler(void);

void MX_USB_DEVICE_Init(void)
{
  if (USBD_Init(&hUsbDeviceHS, &FS_Desc, DEVICE_FS) != USBD_OK)
    Error_Handler();

  if (USBD_RegisterClass(&hUsbDeviceHS, &USBD_CDC) != USBD_OK)
    Error_Handler();

  if (USBD_CDC_RegisterInterface(&hUsbDeviceHS, &USBD_Interface_fops_FS) != USBD_OK)
    Error_Handler();

  if (USBD_Start(&hUsbDeviceHS) != USBD_OK)
    Error_Handler();
}
