/*
 * Dataset evaluation mode for FRDM-MCXN947.
 * No camera. No video streaming.
 */

#include "board_init.h"
#include "demo_info.h"
#include "fsl_debug_console.h"
#include "model.h"
#include "timer.h"

int main(void)
{
    BOARD_Init();
    TIMER_Init();
    DEMO_PrintInfo();

    PRINTF("\r\n[APP] FRDM-MCXN947 dataset evaluation mode\r\n");
    PRINTF("[APP] No camera, no video stream.\r\n");
    PRINTF("[APP] Host sends int8 input tensor over USB CDC.\r\n");

    person_det();

    while (1)
    {
    }
}