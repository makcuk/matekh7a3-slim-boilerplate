#include "usbd_conf.h"
#include "usbd_core.h"
#include "periph_init.h"

extern void Error_Handler(void);

static uint32_t usbd_static_buffer[512];
static volatile uint32_t usb_sof_ticks = 0;

void *USBD_static_malloc(uint32_t size)
{
  if (size > sizeof(usbd_static_buffer))
    return NULL;

  return usbd_static_buffer;
}

void USBD_static_free(void *p)
{
  UNUSED(p);
}

USBD_StatusTypeDef USBD_LL_Init(USBD_HandleTypeDef *pdev)
{
  pdev->dev_speed = USBD_SPEED_FULL; /* Full Speed (HSI48) */
  hpcd_USB_OTG1_HS.pData = pdev;
  pdev->pData = &hpcd_USB_OTG1_HS;

  MX_USB_OTG1_HS_PCD_Init();

  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_DeInit(USBD_HandleTypeDef *pdev)
{
  HAL_PCD_DeInit(pdev->pData);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Start(USBD_HandleTypeDef *pdev)
{
  HAL_PCD_Start(pdev->pData);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Stop(USBD_HandleTypeDef *pdev)
{
  HAL_PCD_Stop(pdev->pData);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_OpenEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr,
                                  uint8_t ep_type, uint16_t ep_mps)
{
  HAL_PCD_EP_Open(pdev->pData, ep_addr, ep_mps, ep_type);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_CloseEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr)
{
  HAL_PCD_EP_Close(pdev->pData, ep_addr);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_FlushEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr)
{
  HAL_PCD_EP_Flush(pdev->pData, ep_addr);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_StallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr)
{
  HAL_PCD_EP_SetStall(pdev->pData, ep_addr);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_ClearStallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr)
{
  HAL_PCD_EP_ClrStall(pdev->pData, ep_addr);
  return USBD_OK;
}

uint8_t USBD_LL_IsStallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr)
{
  PCD_HandleTypeDef *hpcd = (PCD_HandleTypeDef *)pdev->pData;
  uint8_t epnum = ep_addr & 0x7FU;

  if ((ep_addr & 0x80U) != 0U)
    return hpcd->IN_ep[epnum].is_stall;

  return hpcd->OUT_ep[epnum].is_stall;
}

USBD_StatusTypeDef USBD_LL_SetUSBAddress(USBD_HandleTypeDef *pdev, uint8_t dev_addr)
{
  HAL_PCD_SetAddress(pdev->pData, dev_addr);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_Transmit(USBD_HandleTypeDef *pdev, uint8_t ep_addr,
                                    uint8_t *pbuf, uint32_t size)
{
  HAL_PCD_EP_Transmit(pdev->pData, ep_addr, pbuf, size);
  return USBD_OK;
}

USBD_StatusTypeDef USBD_LL_PrepareReceive(USBD_HandleTypeDef *pdev, uint8_t ep_addr,
                                          uint8_t *pbuf, uint32_t size)
{
  HAL_PCD_EP_Receive(pdev->pData, ep_addr, pbuf, size);
  return USBD_OK;
}

uint32_t USBD_LL_GetRxDataSize(USBD_HandleTypeDef *pdev, uint8_t ep_addr)
{
  return HAL_PCD_EP_GetRxCount(pdev->pData, ep_addr);
}

void USBD_LL_Delay(uint32_t Delay)
{
  HAL_Delay(Delay);
}

void HAL_PCD_MspInit(PCD_HandleTypeDef *pcdHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if (pcdHandle->Instance == USB_OTG_HS)
  {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USB_OTG_HS_CLK_ENABLE();

    /* Debug Pulse: Blue LED ON for 1s to prove MspInit ran */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_14, GPIO_PIN_SET);
    HAL_Delay(1000);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_14, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = GPIO_PIN_11 | GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF10_OTG1_HS;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(OTG_HS_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(OTG_HS_IRQn);
  }
}

void HAL_PCD_MspDeInit(PCD_HandleTypeDef *pcdHandle)
{
  if (pcdHandle->Instance == USB_OTG_HS)
  {
    __HAL_RCC_USB_OTG_HS_CLK_DISABLE();
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_11 | GPIO_PIN_12);
    HAL_NVIC_DisableIRQ(OTG_HS_IRQn);
  }
}

void HAL_PCD_SetupStageCallback(PCD_HandleTypeDef *pcdHandle)
{
  USBD_LL_SetupStage(pcdHandle->pData, (uint8_t *)pcdHandle->Setup);
}

void HAL_PCD_DataOutStageCallback(PCD_HandleTypeDef *pcdHandle, uint8_t epnum)
{
  USBD_LL_DataOutStage(pcdHandle->pData, epnum, pcdHandle->OUT_ep[epnum].xfer_buff);
}

void HAL_PCD_DataInStageCallback(PCD_HandleTypeDef *pcdHandle, uint8_t epnum)
{
  USBD_LL_DataInStage(pcdHandle->pData, epnum, pcdHandle->IN_ep[epnum].xfer_buff);
}

void HAL_PCD_SOFCallback(PCD_HandleTypeDef *pcdHandle)
{
  usb_sof_ticks++;
  USBD_LL_SOF(pcdHandle->pData);
}

void HAL_PCD_ResetCallback(PCD_HandleTypeDef *pcdHandle)
{
  USBD_SpeedTypeDef speed = USBD_SPEED_FULL;

  USBD_LL_SetSpeed(pcdHandle->pData, speed);
  USBD_LL_Reset(pcdHandle->pData);
}

void HAL_PCD_SuspendCallback(PCD_HandleTypeDef *pcdHandle)
{
  USBD_LL_Suspend(pcdHandle->pData);
}

void HAL_PCD_ResumeCallback(PCD_HandleTypeDef *pcdHandle)
{
  USBD_LL_Resume(pcdHandle->pData);
}

void HAL_PCD_ISOOUTIncompleteCallback(PCD_HandleTypeDef *pcdHandle, uint8_t epnum)
{
  USBD_LL_IsoOUTIncomplete(pcdHandle->pData, epnum);
}

void HAL_PCD_ISOINIncompleteCallback(PCD_HandleTypeDef *pcdHandle, uint8_t epnum)
{
  USBD_LL_IsoINIncomplete(pcdHandle->pData, epnum);
}

void HAL_PCD_ConnectCallback(PCD_HandleTypeDef *pcdHandle)
{
  USBD_LL_DevConnected(pcdHandle->pData);
}

void HAL_PCD_DisconnectCallback(PCD_HandleTypeDef *pcdHandle)
{
  USBD_LL_DevDisconnected(pcdHandle->pData);
}

uint32_t usb_sof_count(void)
{
  return usb_sof_ticks;
}
