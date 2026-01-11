#include "stm32h7xx_hal.h"

void probe(void) {
    void* p;
    p = (void*)USB_OTG_HS;
    // p = (void*)USB2_OTG_FS;
    // p = (void*)USB_OTG_FS;
    
    // int x = OTG_FS_IRQn;
    // int x = OTG2_EP1_OUT_IRQn;
    // int x = USB2_OTG_FS_IRQn;
    
    // int y = GPIO_AF9_OTG2_FS;
    // int y = GPIO_AF9_OTG_FS;
    // int y = GPIO_AF10_OTG2_FS;
}
