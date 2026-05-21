#include "model_runner.h"

#include <new>
#include "fsl_debug_console.h"

static void PrintInt32Safe(int32_t v)
{
    if (v < 0)
    {
        PRINTF("-");
        PRINTF("%u", (unsigned)(-v));
    }
    else
    {
        PRINTF("%u", (unsigned)v);
    }
}

static void PrintUInt9Digits(uint32_t v)
{
    uint32_t div = 100000000U;

    while (div > 0U)
    {
        uint32_t digit = v / div;
        PRINTF("%u", (unsigned)digit);
        v %= div;
        div /= 10U;
    }
}

static void PrintScaleSafe(float scale)
{
    if (scale < 0.0f)
    {
        PRINTF("-");
        scale = -scale;
    }

    uint32_t int_part = (uint32_t)scale;
    float frac_f = scale - (float)int_part;

    uint32_t frac_part = (uint32_t)(frac_f * 1000000000.0f + 0.5f);

    if (frac_part >= 1000000000U)
    {
        int_part += 1U;
        frac_part -= 1000000000U;
    }

    PRINTF("%u.", (unsigned)int_part);
    PrintUInt9Digits(frac_part);
}

static void PrintTensorShapeAndQuant(const char *prefix, const TfLiteTensor *t)
{
    PRINTF("%s shape=[", prefix);

    for (int i = 0; i < t->dims->size; ++i)
    {
        PRINTF("%d", t->dims->data[i]);

        if (i + 1 < t->dims->size)
        {
            PRINTF(",");
        }
    }

    PRINTF("] type=%d scale=", (int)t->type);
    PrintScaleSafe(t->params.scale);

    PRINTF(" zp=");
    PrintInt32Safe((int32_t)t->params.zero_point);

    PRINTF(" bytes=%u\r\n", (unsigned)t->bytes);
}

bool ModelContext_Init(ModelContext *ctx,
                       const char *name,
                       const unsigned char *model_data,
                       unsigned int model_len,
                       tflite::MicroOpResolver &resolver,
                       uint8_t *arena,
                       size_t arena_size)
{
    return ModelContext_InitEx(ctx,
                               name,
                               model_data,
                               model_len,
                               resolver,
                               arena,
                               arena_size,
                               true);
}

bool ModelContext_InitEx(ModelContext *ctx,
                         const char *name,
                         const unsigned char *model_data,
                         unsigned int model_len,
                         tflite::MicroOpResolver &resolver,
                         uint8_t *arena,
                         size_t arena_size,
                         bool verbose)
{
    ctx->name        = name;
    ctx->model_data  = model_data;
    ctx->model_len   = model_len;
    ctx->arena       = arena;
    ctx->arena_size  = arena_size;
    ctx->model       = nullptr;
    ctx->interpreter = nullptr;
    ctx->input       = nullptr;
    ctx->output      = nullptr;
    ctx->arena_used  = 0;

    if (verbose)
    {
        PRINTF("\r\nInit model: %s\r\n", name);
        PRINTF("  model size  = %u bytes\r\n", model_len);
        PRINTF("  arena total = %u bytes\r\n", (unsigned)arena_size);
    }

    ctx->model = tflite::GetModel(model_data);

    if (ctx->model->version() != TFLITE_SCHEMA_VERSION)
    {
        PRINTF("[%s] ERROR: bad schema version. model=%d runtime=%d\r\n",
               name,
               ctx->model->version(),
               TFLITE_SCHEMA_VERSION);
        return false;
    }

    ctx->interpreter = new (ctx->interpreter_storage)
        tflite::MicroInterpreter(ctx->model,
                                  resolver,
                                  arena,
                                  arena_size);

    TfLiteStatus alloc_status = ctx->interpreter->AllocateTensors();

    if (alloc_status != kTfLiteOk)
    {
        PRINTF("[%s] ERROR: AllocateTensors failed\r\n", name);
        return false;
    }

    ctx->input  = ctx->interpreter->input(0);
    ctx->output = ctx->interpreter->output(0);

    ctx->arena_used = ctx->interpreter->arena_used_bytes();

    if (verbose)
    {
        PRINTF("[%s] AllocateTensors OK\r\n", name);
        PRINTF("[%s] arena used = %u / %u bytes\r\n",
               name,
               (unsigned)ctx->arena_used,
               (unsigned)ctx->arena_size);

        ModelContext_PrintTensorInfo(ctx);
    }

    return true;
}

bool ModelContext_Invoke(ModelContext *ctx)
{
    TfLiteStatus st = ctx->interpreter->Invoke();

    if (st != kTfLiteOk)
    {
        PRINTF("[%s] ERROR: Invoke failed\r\n", ctx->name);
        return false;
    }

    return true;
}

void ModelContext_PrintTensorInfo(const ModelContext *ctx)
{
    PRINTF("---- %s tensor info ----\r\n", ctx->name);
    PrintTensorShapeAndQuant("input ", ctx->input);
    PrintTensorShapeAndQuant("output", ctx->output);
}

bool ModelContext_CheckTensorShape(const TfLiteTensor *t,
                                   int d0,
                                   int d1,
                                   int d2,
                                   int d3,
                                   const char *name)
{
    if (t == nullptr)
    {
        PRINTF("ERROR: tensor %s is null\r\n", name);
        return false;
    }

    if (t->dims->size != 4)
    {
        PRINTF("ERROR: tensor %s dims size = %d, expected 4\r\n",
               name,
               t->dims->size);
        return false;
    }

    if (t->dims->data[0] != d0 ||
        t->dims->data[1] != d1 ||
        t->dims->data[2] != d2 ||
        t->dims->data[3] != d3)
    {
        PRINTF("ERROR: bad shape for %s. Got [", name);

        for (int i = 0; i < t->dims->size; ++i)
        {
            PRINTF("%d", t->dims->data[i]);

            if (i + 1 < t->dims->size)
            {
                PRINTF(",");
            }
        }

        PRINTF("], expected [%d,%d,%d,%d]\r\n",
               d0, d1, d2, d3);

        return false;
    }

    return true;
}