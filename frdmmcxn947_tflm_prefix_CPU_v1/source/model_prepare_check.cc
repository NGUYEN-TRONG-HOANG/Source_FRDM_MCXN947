#include "fsl_debug_console.h"

#include "prefix_model_data.h"
#include "suffix_model_data.h"
#include "patch_model_config.h"

void PrintPreparedModelsInfo(void)
{
    PRINTF("Prepared models:\r\n");

    PRINTF("  prefix: %s, size=%u bytes\r\n",
           PREFIX_MODEL_NAME,
           g_prefix_model_data_len);

    PRINTF("  suffix: %s, size=%u bytes\r\n",
           SUFFIX_MODEL_NAME,
           g_suffix_model_data_len);

    PRINTF("  prefix arena=%u bytes\r\n", PREFIX_ARENA_BYTES);
    PRINTF("  suffix arena=%u bytes\r\n", SUFFIX_ARENA_BYTES);
}