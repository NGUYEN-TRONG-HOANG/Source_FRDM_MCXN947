#include "npu_model_registry.h"

namespace npu_prefix {
#include "prefix_patch_stage2_1_p4_fixed_52x60_qat_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m00 {
#include "00_G00_s21_to_p1__G00_s21_to_p1_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m01 {
#include "01_seg01_s21_to_s30dw__seg01_s21_to_s30dw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m02 {
#include "02_seg02_s30dw_to_s30__seg02_s30dw_to_s30_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m03 {
#include "03_seg03_s30_to_s31dw__seg03_s30_to_s31dw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m04 {
#include "04_seg04_s31dw_to_s31__seg04_s31dw_to_s31_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m05 {
#include "05_seg05_s31_to_s32dw__seg05_s31_to_s32dw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m06 {
#include "06_seg06_s32dw_to_s32__seg06_s32dw_to_s32_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m07 {
#include "07_G02_s32_to_p2__G02_s32_to_p2_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m08 {
#include "08_A13_p1_p2_to_add12__A13_p1_p2_to_add12_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m09 {
#include "09_seg08_s32_to_s40dw__seg08_s32_to_s40dw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m10 {
#include "10_seg09_s40dw_to_s40__seg09_s40dw_to_s40_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m11 {
#include "11_seg10_s40_to_s41dw__seg10_s40_to_s41dw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m12 {
#include "12_seg11_s41dw_to_s41__seg11_s41dw_to_s41_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m13 {
#include "13_G04_s41_to_p3__G04_s41_to_p3_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m14 {
#include "14_A14_add12_p3_to_add123__A14_add12_p3_to_add123_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m15 {
#include "15_G05_add123_to_red__G05_add123_to_red_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m16 {
#include "16_seg16_red_to_s1dw__seg16_red_to_s1dw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m17 {
#include "17_seg17_s1dw_to_s1__seg17_s1dw_to_s1_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m18 {
#include "18_seg18_s1_to_o1__seg18_s1_to_o1_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m19 {
#include "19_seg19_red_to_s2adw__seg19_red_to_s2adw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m20 {
#include "20_seg20_s2adw_to_s2a__seg20_s2adw_to_s2a_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m21 {
#include "21_seg21_s2a_to_s2bdw__seg21_s2a_to_s2bdw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m22 {
#include "22_seg22_s2bdw_to_s2b__seg22_s2bdw_to_s2b_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m23 {
#include "23_seg23_s2b_to_o2__seg23_s2b_to_o2_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m24 {
#include "24_A31_o1_o2_to_sum12__A31_o1_o2_to_sum12_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m25 {
#include "25_seg24_red_to_s3adw__seg24_red_to_s3adw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m26 {
#include "26_seg25_s3adw_to_s3a__seg25_s3adw_to_s3a_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m27 {
#include "27_seg26_s3a_to_s3bdw__seg26_s3a_to_s3bdw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m28 {
#include "28_seg27_s3bdw_to_s3b__seg27_s3bdw_to_s3b_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m29 {
#include "29_seg28_s3b_to_s3cdw__seg28_s3b_to_s3cdw_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m30 {
#include "30_seg29_s3cdw_to_s3c__seg29_s3cdw_to_s3c_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m31 {
#include "31_seg30_s3c_to_o3__seg30_s3c_to_o3_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m32 {
#include "32_A32_sum12_o3_to_sum123__A32_sum12_o3_to_sum123_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m33 {
#include "33_A33_red_sum123_to_sppadd__A33_red_sum123_to_sppadd_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

namespace npu_m34 {
#include "34_G09_sppadd_to_out__G09_sppadd_to_out_int8_npu.h"
}
#undef MODEL_NAME
#undef MODEL_SIZE

const npu_model_desc_t g_prefix_patch_model = {
    "prefix_patch_stage2_1_p4_fixed_52x60",
    npu_prefix::model_data,
    npu_prefix::model_data_len,
    "patch_input",
    "patch_output",
    1
};

const npu_model_desc_t g_all_npu_suffix_models[35] = {
    {
        "00_G00_s21_to_p1",
        npu_m00::model_data,
        npu_m00::model_data_len,
        "s21",
        "p1",
        1
    },
    {
        "01_seg01_s21_to_s30dw",
        npu_m01::model_data,
        npu_m01::model_data_len,
        "s21",
        "s30dw",
        1
    },
    {
        "02_seg02_s30dw_to_s30",
        npu_m02::model_data,
        npu_m02::model_data_len,
        "s30dw",
        "s30",
        1
    },
    {
        "03_seg03_s30_to_s31dw",
        npu_m03::model_data,
        npu_m03::model_data_len,
        "s30",
        "s31dw",
        1
    },
    {
        "04_seg04_s31dw_to_s31",
        npu_m04::model_data,
        npu_m04::model_data_len,
        "s31dw",
        "s31",
        1
    },
    {
        "05_seg05_s31_to_s32dw",
        npu_m05::model_data,
        npu_m05::model_data_len,
        "s31",
        "s32dw",
        1
    },
    {
        "06_seg06_s32dw_to_s32",
        npu_m06::model_data,
        npu_m06::model_data_len,
        "s32dw",
        "s32",
        1
    },
    {
        "07_G02_s32_to_p2",
        npu_m07::model_data,
        npu_m07::model_data_len,
        "s32",
        "p2",
        1
    },
    {
        "08_A13_p1_p2_to_add12",
        npu_m08::model_data,
        npu_m08::model_data_len,
        "p1,p2",
        "add12",
        2
    },
    {
        "09_seg08_s32_to_s40dw",
        npu_m09::model_data,
        npu_m09::model_data_len,
        "s32",
        "s40dw",
        1
    },
    {
        "10_seg09_s40dw_to_s40",
        npu_m10::model_data,
        npu_m10::model_data_len,
        "s40dw",
        "s40",
        1
    },
    {
        "11_seg10_s40_to_s41dw",
        npu_m11::model_data,
        npu_m11::model_data_len,
        "s40",
        "s41dw",
        1
    },
    {
        "12_seg11_s41dw_to_s41",
        npu_m12::model_data,
        npu_m12::model_data_len,
        "s41dw",
        "s41",
        1
    },
    {
        "13_G04_s41_to_p3",
        npu_m13::model_data,
        npu_m13::model_data_len,
        "s41",
        "p3",
        1
    },
    {
        "14_A14_add12_p3_to_add123",
        npu_m14::model_data,
        npu_m14::model_data_len,
        "add12,p3",
        "add123",
        2
    },
    {
        "15_G05_add123_to_red",
        npu_m15::model_data,
        npu_m15::model_data_len,
        "add123",
        "red",
        1
    },
    {
        "16_seg16_red_to_s1dw",
        npu_m16::model_data,
        npu_m16::model_data_len,
        "red",
        "s1dw",
        1
    },
    {
        "17_seg17_s1dw_to_s1",
        npu_m17::model_data,
        npu_m17::model_data_len,
        "s1dw",
        "s1",
        1
    },
    {
        "18_seg18_s1_to_o1",
        npu_m18::model_data,
        npu_m18::model_data_len,
        "s1",
        "o1",
        1
    },
    {
        "19_seg19_red_to_s2adw",
        npu_m19::model_data,
        npu_m19::model_data_len,
        "red",
        "s2adw",
        1
    },
    {
        "20_seg20_s2adw_to_s2a",
        npu_m20::model_data,
        npu_m20::model_data_len,
        "s2adw",
        "s2a",
        1
    },
    {
        "21_seg21_s2a_to_s2bdw",
        npu_m21::model_data,
        npu_m21::model_data_len,
        "s2a",
        "s2bdw",
        1
    },
    {
        "22_seg22_s2bdw_to_s2b",
        npu_m22::model_data,
        npu_m22::model_data_len,
        "s2bdw",
        "s2b",
        1
    },
    {
        "23_seg23_s2b_to_o2",
        npu_m23::model_data,
        npu_m23::model_data_len,
        "s2b",
        "o2",
        1
    },
    {
        "24_A31_o1_o2_to_sum12",
        npu_m24::model_data,
        npu_m24::model_data_len,
        "o1,o2",
        "sum12",
        2
    },
    {
        "25_seg24_red_to_s3adw",
        npu_m25::model_data,
        npu_m25::model_data_len,
        "red",
        "s3adw",
        1
    },
    {
        "26_seg25_s3adw_to_s3a",
        npu_m26::model_data,
        npu_m26::model_data_len,
        "s3adw",
        "s3a",
        1
    },
    {
        "27_seg26_s3a_to_s3bdw",
        npu_m27::model_data,
        npu_m27::model_data_len,
        "s3a",
        "s3bdw",
        1
    },
    {
        "28_seg27_s3bdw_to_s3b",
        npu_m28::model_data,
        npu_m28::model_data_len,
        "s3bdw",
        "s3b",
        1
    },
    {
        "29_seg28_s3b_to_s3cdw",
        npu_m29::model_data,
        npu_m29::model_data_len,
        "s3b",
        "s3cdw",
        1
    },
    {
        "30_seg29_s3cdw_to_s3c",
        npu_m30::model_data,
        npu_m30::model_data_len,
        "s3cdw",
        "s3c",
        1
    },
    {
        "31_seg30_s3c_to_o3",
        npu_m31::model_data,
        npu_m31::model_data_len,
        "s3c",
        "o3",
        1
    },
    {
        "32_A32_sum12_o3_to_sum123",
        npu_m32::model_data,
        npu_m32::model_data_len,
        "sum12,o3",
        "sum123",
        2
    },
    {
        "33_A33_red_sum123_to_sppadd",
        npu_m33::model_data,
        npu_m33::model_data_len,
        "red,sum123",
        "sppadd",
        2
    },
    {
        "34_G09_sppadd_to_out",
        npu_m34::model_data,
        npu_m34::model_data_len,
        "sppadd",
        "output_det",
        1
    }
};



