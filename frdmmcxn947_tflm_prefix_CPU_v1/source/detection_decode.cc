#include "detection_decode.h"

#include "fsl_debug_console.h"
#include "patch_person_config.h"

static float AbsF(float x)
{
    return (x < 0.0f) ? -x : x;
}

static float MaxF(float a, float b)
{
    return (a > b) ? a : b;
}

static float MinF(float a, float b)
{
    return (a < b) ? a : b;
}

static float ClampF(float x, float lo, float hi)
{
    if (x < lo)
    {
        return lo;
    }

    if (x > hi)
    {
        return hi;
    }

    return x;
}

// Bring-up approximation, không cần libm.
// sigmoid(x) xấp xỉ trong [0,1].
static float SigmoidApprox(float x)
{
    return 0.5f + 0.5f * (x / (1.0f + AbsF(x)));
}

// tanh(x) xấp xỉ trong [-1,1].
static float TanhApprox(float x)
{
    return x / (1.0f + AbsF(x));
}

static float DequantSuffixOutput(int8_t q)
{
    return ((int32_t)q - SUFFIX_OUTPUT_ZP) * SUFFIX_OUTPUT_SCALE;
}

// score >= 0.45 tương đương obj_logit >= logit(0.45).
// logit(0.45) = ln(0.45 / 0.55) ≈ -0.2006707.
// Dùng ngưỡng logit giúp tránh phụ thuộc expf trong bước lọc.
#define DET_CONF_LOGIT_THRESH   (-0.2006707f)

int DecodeDetections(const int8_t *output,
                     Detection *detections,
                     int max_detections)
{
    int count = 0;

    for (int gy = 0; gy < DET_GRID_H; ++gy)
    {
        for (int gx = 0; gx < DET_GRID_W; ++gx)
        {
            const int base = ((gy * DET_GRID_W + gx) * DET_OUT_CH);

            const float obj_logit = DequantSuffixOutput(output[base + 0]);

            if (obj_logit < DET_CONF_LOGIT_THRESH)
            {
                continue;
            }

            if (count >= max_detections)
            {
                return count;
            }

            const float tx_raw = DequantSuffixOutput(output[base + 1]);
            const float ty_raw = DequantSuffixOutput(output[base + 2]);
            const float bw_raw = DequantSuffixOutput(output[base + 3]);
            const float bh_raw = DequantSuffixOutput(output[base + 4]);

            const float score = SigmoidApprox(obj_logit);

            const float tx = TanhApprox(tx_raw);
            const float ty = TanhApprox(ty_raw);
            const float bw = SigmoidApprox(bw_raw);
            const float bh = SigmoidApprox(bh_raw);

            const float cx = ((float)gx + tx) / (float)DET_GRID_W;
            const float cy = ((float)gy + ty) / (float)DET_GRID_H;

            Detection *d = &detections[count++];

            d->x1 = ClampF(cx - bw * 0.5f, 0.0f, 1.0f);
            d->y1 = ClampF(cy - bh * 0.5f, 0.0f, 1.0f);
            d->x2 = ClampF(cx + bw * 0.5f, 0.0f, 1.0f);
            d->y2 = ClampF(cy + bh * 0.5f, 0.0f, 1.0f);

            d->score = score;
            d->gx = gx;
            d->gy = gy;
            d->keep = 1;
        }
    }

    return count;
}

static float BoxIoU(const Detection *a, const Detection *b)
{
    const float xx1 = MaxF(a->x1, b->x1);
    const float yy1 = MaxF(a->y1, b->y1);
    const float xx2 = MinF(a->x2, b->x2);
    const float yy2 = MinF(a->y2, b->y2);

    const float w = MaxF(0.0f, xx2 - xx1);
    const float h = MaxF(0.0f, yy2 - yy1);

    const float inter = w * h;

    const float area_a =
        MaxF(0.0f, a->x2 - a->x1) *
        MaxF(0.0f, a->y2 - a->y1);

    const float area_b =
        MaxF(0.0f, b->x2 - b->x1) *
        MaxF(0.0f, b->y2 - b->y1);

    const float denom = area_a + area_b - inter;

    if (denom <= 0.0f)
    {
        return 0.0f;
    }

    return inter / denom;
}

static void SortByScoreDesc(Detection *detections, int n)
{
    for (int i = 0; i < n - 1; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            if (detections[j].score > detections[i].score)
            {
                Detection tmp = detections[i];
                detections[i] = detections[j];
                detections[j] = tmp;
            }
        }
    }
}

int ApplyNms(Detection *detections,
             int num_detections,
             float iou_thresh)
{
    SortByScoreDesc(detections, num_detections);

    for (int i = 0; i < num_detections; ++i)
    {
        if (!detections[i].keep)
        {
            continue;
        }

        for (int j = i + 1; j < num_detections; ++j)
        {
            if (!detections[j].keep)
            {
                continue;
            }

            if (BoxIoU(&detections[i], &detections[j]) > iou_thresh)
            {
                detections[j].keep = 0;
            }
        }
    }

    int kept = 0;

    for (int i = 0; i < num_detections; ++i)
    {
        if (detections[i].keep)
        {
            if (kept != i)
            {
                detections[kept] = detections[i];
            }

            kept++;
        }
    }

    return kept;
}

static void PrintFloat3(float x)
{
    if (x < 0.0f)
    {
        PRINTF("-");
        x = -x;
    }

    int ip = (int)x;
    int fp = (int)((x - (float)ip) * 1000.0f + 0.5f);

    if (fp >= 1000)
    {
        ip += 1;
        fp -= 1000;
    }

    PRINTF("%d.%03d", ip, fp);
}

void PrintDetections(const Detection *detections,
                     int num_detections)
{
    for (int i = 0; i < num_detections; ++i)
    {
        const Detection *d = &detections[i];

        int x1_px = (int)(d->x1 * MODEL_IMAGE_W + 0.5f);
        int y1_px = (int)(d->y1 * MODEL_IMAGE_H + 0.5f);
        int x2_px = (int)(d->x2 * MODEL_IMAGE_W + 0.5f);
        int y2_px = (int)(d->y2 * MODEL_IMAGE_H + 0.5f);

        if (x1_px < 0) x1_px = 0;
        if (y1_px < 0) y1_px = 0;
        if (x2_px > MODEL_IMAGE_W) x2_px = MODEL_IMAGE_W;
        if (y2_px > MODEL_IMAGE_H) y2_px = MODEL_IMAGE_H;

        PRINTF("det[%d] grid=(%d,%d) score=",
               i,
               d->gx,
               d->gy);

        PrintFloat3(d->score);

        PRINTF(" norm=[");

        PrintFloat3(d->x1);
        PRINTF(",");
        PrintFloat3(d->y1);
        PRINTF(",");
        PrintFloat3(d->x2);
        PRINTF(",");
        PrintFloat3(d->y2);

        PRINTF("] pixel=[%d,%d,%d,%d]\r\n",
               x1_px,
               y1_px,
               x2_px,
               y2_px);
    }
}