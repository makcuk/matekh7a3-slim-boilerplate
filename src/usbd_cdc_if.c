#include "usbd_cdc_if.h"
#include "usb_device.h"
#include "stm32h7xx_hal.h"

extern USBD_HandleTypeDef hUsbDeviceHS;

static int8_t CDC_Init(void);
static int8_t CDC_DeInit(void);
static int8_t CDC_Control(uint8_t cmd, uint8_t *pbuf, uint16_t length);
static int8_t CDC_Receive(uint8_t *pbuf, uint32_t *Len);
static int8_t CDC_TransmitCplt(uint8_t *pbuf, uint32_t *Len, uint8_t epnum);

USBD_CDC_ItfTypeDef USBD_Interface_fops_FS =
{
  CDC_Init,
  CDC_DeInit,
  CDC_Control,
  CDC_Receive,
  CDC_TransmitCplt
};

static volatile uint8_t usb_cdc_ready = 0;

static uint8_t UserRxBufferFS[APP_RX_DATA_SIZE] __attribute__((aligned(32)));
static uint8_t UserTxBufferFS[APP_TX_DATA_SIZE] __attribute__((aligned(32)));

static uint32_t usb_cache_aligned_len(uint32_t len)
{
  return (len + 31U) & ~31U;
}

static USBD_CDC_LineCodingTypeDef LineCoding =
{
  115200,
  0x00,
  0x00,
  0x08
};

static int8_t CDC_Init(void)
{
  usb_cdc_ready = 1;
  USBD_CDC_SetTxBuffer(&hUsbDeviceHS, UserTxBufferFS, 0);
  USBD_CDC_SetRxBuffer(&hUsbDeviceHS, UserRxBufferFS);
  USBD_CDC_ReceivePacket(&hUsbDeviceHS);
  return (USBD_OK);
}

static int8_t CDC_DeInit(void)
{
  usb_cdc_ready = 0;
  return (USBD_OK);
}

static int8_t CDC_Control(uint8_t cmd, uint8_t *pbuf, uint16_t length)
{
  UNUSED(length);

  switch (cmd)
  {
    case CDC_SET_LINE_CODING:
      LineCoding.bitrate = (uint32_t)(pbuf[0] | (pbuf[1] << 8) |
                                      (pbuf[2] << 16) | (pbuf[3] << 24));
      LineCoding.format = pbuf[4];
      LineCoding.paritytype = pbuf[5];
      LineCoding.datatype = pbuf[6];
      break;
    case CDC_GET_LINE_CODING:
      pbuf[0] = (uint8_t)(LineCoding.bitrate);
      pbuf[1] = (uint8_t)(LineCoding.bitrate >> 8);
      pbuf[2] = (uint8_t)(LineCoding.bitrate >> 16);
      pbuf[3] = (uint8_t)(LineCoding.bitrate >> 24);
      pbuf[4] = LineCoding.format;
      pbuf[5] = LineCoding.paritytype;
      pbuf[6] = LineCoding.datatype;
      break;
    default:
      break;
  }

  return (USBD_OK);
}

static int8_t CDC_Receive(uint8_t *pbuf, uint32_t *Len)
{
  UNUSED(pbuf);
  UNUSED(Len);

  SCB_InvalidateDCache_by_Addr((uint32_t *)UserRxBufferFS,
                               usb_cache_aligned_len(APP_RX_DATA_SIZE));
  USBD_CDC_SetRxBuffer(&hUsbDeviceHS, UserRxBufferFS);
  USBD_CDC_ReceivePacket(&hUsbDeviceHS);

  return (USBD_OK);
}

static int8_t CDC_TransmitCplt(uint8_t *pbuf, uint32_t *Len, uint8_t epnum)
{
  UNUSED(pbuf);
  UNUSED(Len);
  UNUSED(epnum);

  return (USBD_OK);
}

uint8_t CDC_Transmit_FS(uint8_t *buf, uint16_t len)
{
  USBD_CDC_HandleTypeDef *hcdc =
      (USBD_CDC_HandleTypeDef *)hUsbDeviceHS.pClassData;

  if (hcdc == NULL)
    return USBD_FAIL;

  if (len > APP_TX_DATA_SIZE)
    return USBD_FAIL;

  if (hcdc->TxState != 0)
    return USBD_BUSY;

  memcpy(UserTxBufferFS, buf, len);
  SCB_CleanDCache_by_Addr((uint32_t *)UserTxBufferFS,
                          usb_cache_aligned_len(len));
  USBD_CDC_SetTxBuffer(&hUsbDeviceHS, UserTxBufferFS, len);
  return USBD_CDC_TransmitPacket(&hUsbDeviceHS);
}

uint8_t usb_cdc_is_ready(void)
{
  return usb_cdc_ready;
}
