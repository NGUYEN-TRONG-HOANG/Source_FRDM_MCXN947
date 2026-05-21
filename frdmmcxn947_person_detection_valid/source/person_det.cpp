/*
 * Dataset evaluation mode:
 * Host sends prepared int8 BGR input tensor [1,128,160,3].
 * Board runs TFLM/Neutron inference.
 * Board returns raw int8 output [1,16,20,8].
 */

#include <stdint.h>
#include <string.h>

#include "fsl_debug_console.h"
#include "model.h"
#include "timer.h"
#include "virtual_com.h"

extern "C" {

#define EVAL_INPUT_BYTES   (128u * 160u * 3u)
#define EVAL_OUTPUT_BYTES  (16u * 20u * 8u)

#define MCX_REQ_MAGIC      (0x3158434Du)  /* little-endian bytes: M C X 1 */
#define MCX_ACK_MAGIC      (0x4B43414Du)  /* little-endian bytes: M A C K */
#define MCX_RSP_MAGIC      (0x5258434Du)  /* little-endian bytes: M C X R */

#define MCX_STATUS_OK              (0u)
#define MCX_STATUS_BAD_MAGIC       (1u)
#define MCX_STATUS_BAD_INPUT_SIZE  (2u)
#define MCX_STATUS_BAD_INPUT_CRC   (3u)
#define MCX_STATUS_INVOKE_FAIL     (4u)
#define MCX_STATUS_BAD_TENSOR      (5u)

#pragma pack(push, 1)

typedef struct
{
    uint32_t magic;
    uint32_t image_id;
    uint32_t input_len;
    uint32_t input_crc32;
} eval_req_header_t;

typedef struct
{
    uint32_t magic;
    uint32_t status;
} eval_ack_t;

typedef struct
{
    uint32_t magic;
    uint32_t image_id;
    uint32_t status;
    uint32_t invoke_us;
    uint32_t output_len;
    uint32_t output_crc32;
    uint32_t arena_used;
} eval_rsp_header_t;

#pragma pack(pop)


static uint32_t crc32_update(uint32_t crc, const uint8_t *data, uint32_t len)
{
    crc = ~crc;

    for (uint32_t i = 0; i < len; i++)
    {
        crc ^= data[i];

        for (uint32_t j = 0; j < 8; j++)
        {
            uint32_t mask = -(crc & 1u);
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }

    return ~crc;
}


static uint32_t tensor_num_bytes(const tensor_dims_t *dims, tensor_type_t type)
{
    uint32_t n = 1u;

    for (uint32_t i = 0; i < dims->size; i++)
    {
        n *= dims->data[i];
    }

    switch (type)
    {
        case kTensorType_INT8:
        case kTensorType_UINT8:
            return n;

        case kTensorType_FLOAT32:
            return n * 4u;

        default:
            return 0u;
    }
}


static void send_ack(uint32_t status)
{
    eval_ack_t ack;

    ack.magic = MCX_ACK_MAGIC;
    ack.status = status;

    USB_VIDEO_CDC_SendBlocking((uint8_t *)&ack, sizeof(ack));
}


static void send_response(
    uint32_t image_id,
    uint32_t status,
    uint32_t invoke_us,
    uint8_t *output_data,
    uint32_t output_len,
    uint32_t arena_used)
{
    eval_rsp_header_t rsp;

    rsp.magic = MCX_RSP_MAGIC;
    rsp.image_id = image_id;
    rsp.status = status;
    rsp.invoke_us = invoke_us;
    rsp.output_len = output_len;
    rsp.output_crc32 = 0u;
    rsp.arena_used = arena_used;

    if ((status == MCX_STATUS_OK) && (output_data != NULL) && (output_len > 0u))
    {
        rsp.output_crc32 = crc32_update(0u, output_data, output_len);
    }

    USB_VIDEO_CDC_SendBlocking((uint8_t *)&rsp, sizeof(rsp));

    if ((status == MCX_STATUS_OK) && (output_data != NULL) && (output_len > 0u))
    {
        USB_VIDEO_CDC_SendBlocking(output_data, output_len);
    }
}


void person_det(void)
{
    tensor_dims_t inputDims;
    tensor_type_t inputType;
    uint8_t *inputData;

    tensor_dims_t outputDims;
    tensor_type_t outputType;
    uint8_t *outputData;

    size_t arenaSize = 0;
    size_t usedSize = 0;

    PRINTF("\r\n[DATASET_EVAL] Init USB CDC...\r\n");

    USB_VIDEO_CDC_Init();

    while (!USB_VIDEO_CDC_IsReady())
    {
        USB_VIDEO_CDC_Task();
    }

    PRINTF("[DATASET_EVAL] USB CDC ready.\r\n");
    PRINTF("[DATASET_EVAL] Init model...\r\n");

    if (MODEL_Init() != kStatus_Success)
    {
        PRINTF("[DATASET_EVAL][ERR] MODEL_Init failed.\r\n");

        while (1)
        {
        }
    }

    usedSize = MODEL_GetArenaUsedBytes(&arenaSize);

    inputData = MODEL_GetInputTensorData(&inputDims, &inputType);
    outputData = MODEL_GetOutputTensorData(&outputDims, &outputType);

    uint32_t inputBytes = tensor_num_bytes(&inputDims, inputType);
    uint32_t outputBytes = tensor_num_bytes(&outputDims, outputType);

    PRINTF("[DATASET_EVAL] Model name: %s\r\n", MODEL_GetModelName());
    PRINTF("[DATASET_EVAL] Arena used: %u / %u bytes\r\n",
           (uint32_t)usedSize,
           (uint32_t)arenaSize);

    PRINTF("[DATASET_EVAL] Input dims: size=%u [%u,%u,%u,%u], type=%d, bytes=%u\r\n",
           inputDims.size,
           inputDims.data[0],
           inputDims.data[1],
           inputDims.data[2],
           inputDims.data[3],
           inputType,
           inputBytes);

    PRINTF("[DATASET_EVAL] Output dims: size=%u [%u,%u,%u,%u], type=%d, bytes=%u\r\n",
           outputDims.size,
           outputDims.data[0],
           outputDims.data[1],
           outputDims.data[2],
           outputDims.data[3],
           outputType,
           outputBytes);

    if ((inputType != kTensorType_INT8) ||
        (outputType != kTensorType_INT8) ||
        (inputBytes != EVAL_INPUT_BYTES) ||
        (outputBytes != EVAL_OUTPUT_BYTES))
    {
        PRINTF("[DATASET_EVAL][ERR] Tensor shape/type mismatch.\r\n");
        PRINTF("[DATASET_EVAL] Expected input 61440 bytes int8, output 2560 bytes int8.\r\n");

        while (1)
        {
        }
    }

    PRINTF("[DATASET_EVAL] Ready for host packets.\r\n");

    while (1)
    {
        eval_req_header_t req;

        USB_VIDEO_CDC_RecvBlocking((uint8_t *)&req, sizeof(req));

        if (req.magic != MCX_REQ_MAGIC)
        {
            send_ack(MCX_STATUS_BAD_MAGIC);
            continue;
        }

        if (req.input_len != EVAL_INPUT_BYTES)
        {
            send_ack(MCX_STATUS_BAD_INPUT_SIZE);
            continue;
        }

        send_ack(MCX_STATUS_OK);

        /*
         * Input .bin từ Colab đã là:
         * shape [128,160,3], dtype int8, BGR, value = pixel - 128.
         *
         * Không gọi MODEL_ConvertInput().
         * Copy thẳng vào input tensor.
         */
        USB_VIDEO_CDC_RecvBlocking(inputData, EVAL_INPUT_BYTES);

        uint32_t in_crc = crc32_update(0u, inputData, EVAL_INPUT_BYTES);

        if (in_crc != req.input_crc32)
        {
            send_response(
                req.image_id,
                MCX_STATUS_BAD_INPUT_CRC,
                0u,
                outputData,
                0u,
                (uint32_t)usedSize
            );

            continue;
        }

        uint32_t t0 = TIMER_GetTimeInUS();
        status_t st = MODEL_RunInference();
        uint32_t t1 = TIMER_GetTimeInUS();

        if (st != kStatus_Success)
        {
            send_response(
                req.image_id,
                MCX_STATUS_INVOKE_FAIL,
                t1 - t0,
                outputData,
                0u,
                (uint32_t)usedSize
            );

            continue;
        }

        send_response(
            req.image_id,
            MCX_STATUS_OK,
            t1 - t0,
            outputData,
            outputBytes,
            (uint32_t)usedSize
        );
    }
}

}