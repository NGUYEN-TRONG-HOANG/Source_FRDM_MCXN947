#include <stdint.h>
#include <stdbool.h>

#include "fsl_debug_console.h"

#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"

#include "hybrid_config.h"
#include "all_npu_fast.h"

static void APP_BoardInit(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitDebugConsole();
}

int main(void)
{
    APP_BoardInit();

    bool ok = run_all_npu_fast_dummy();

    if (!ok)
    {
        PRINTF("[MAIN] 100-RUN IMAGE ALL-NPU BENCHMARK FAIL\r\n");
    }

    while (1)
    {
    }
}
