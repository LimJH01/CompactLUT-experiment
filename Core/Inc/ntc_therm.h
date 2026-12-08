/* Auto-generated header-only CompactLUT unit: ntc_therm (R=3,K=(4,3),dya) */
#ifndef NTC_THERM_H
#define NTC_THERM_H

#include <stdint.h>

#ifndef COMPACTLUT_MEM_ATTRS_DEFINED
#define COMPACTLUT_MEM_ATTRS_DEFINED
#define COMPACTLUT_ALIGN32      __attribute__((aligned(32)))
#define COMPACTLUT_ONCHIP_ATTR  __attribute__((section(".ccmram_rodata")))
#define COMPACTLUT_OFFCHIP_ATTR __attribute__((section(".rodata")))
#endif

#ifndef COMPACTLUT_BLOCK_META_DEFINED
#define COMPACTLUT_BLOCK_META_DEFINED
typedef struct {
    uint32_t packed;
    float    inv_stride;
} BlockMeta;
#endif

typedef struct {
    float x_min;
    float x_max;
    float y_min;
    float y_max;
    float inv_dx;
    float inv_dy;
    BlockMeta u_root[9];
    BlockMeta v_root[17];
    float u_data[75];
    float v_data[75];
} ntc_therm_Context;

static const ntc_therm_Context k_flash_ntc_therm_ctx COMPACTLUT_OFFCHIP_ATTR COMPACTLUT_ALIGN32 = {
    .x_min = (20.0f),
    .x_max = (80.0f),
    .y_min = (20.0f),
    .y_max = (160.0f),
    .inv_dx = 2.13333333f,
    .inv_dy = 0.914285714f,
    .u_root = {
        { 251920384U, 0.0625f },
        { 251920387U, 0.0625f },
        { 251920390U, 0.0625f },
        { 251920393U, 0.0625f },
        { 251920396U, 0.0625f },
        { 251920399U, 0.0625f },
        { 251920402U, 0.0625f },
        { 21U, 1.0f },
        { 69U, 1.0f }
    },
    .v_root = {
        { 117637120U, 0.125f },
        { 117637123U, 0.125f },
        { 117637126U, 0.125f },
        { 117637129U, 0.125f },
        { 117637132U, 0.125f },
        { 117637135U, 0.125f },
        { 117637138U, 0.125f },
        { 117637141U, 0.125f },
        { 117637144U, 0.125f },
        { 117637147U, 0.125f },
        { 117637150U, 0.125f },
        { 117637153U, 0.125f },
        { 117637156U, 0.125f },
        { 117637159U, 0.125f },
        { 117637162U, 0.125f },
        { 45U, 1.0f },
        { 69U, 1.0f }
    },
    .u_data = {
    -7.36067772f, -0.952970088f, 0.0356618017f, -7.1853652f, -0.703702629f, 0.0237308219f, -7.01590919f, -0.45655188f,
    0.0105464198f, -6.85187483f, -0.210990861f, -0.00402862113f, -6.69286585f, 0.0334929228f, -0.020151265f, -6.53852034f,
    0.277403504f, -0.0380018763f, -6.38850498f, 0.521242023f, -0.0577887036f, -6.24251413f, 0.765512705f, -0.079753451f,
    -6.23351669f, 0.780805647f, -0.0812047571f, -6.22453356f, 0.796102345f, -0.082665734f, -6.2155652f, 0.811403036f,
    -0.0841364488f, -6.20661116f, 0.82670778f, -0.0856169835f, -6.19767141f, 0.842016697f, -0.08710742f, -6.18875027f,
    0.857171714f, -0.0834515467f, -6.17988014f, 0.870920122f, -0.0338319615f, -6.17102385f, 0.884674311f, 0.0157369301f,
    -6.16218185f, 0.89843452f, 0.0652554929f, -6.15335417f, 0.912200749f, 0.114724085f, -6.14456129f, 0.925151527f,
    0.174005404f, -6.13580227f, 0.937338769f, 0.24247767f, -6.12705708f, 0.949533701f, 0.310886145f, -6.11832523f,
    0.961736381f, 0.379231334f, -6.10960722f, 0.973946869f, 0.447513789f, -6.10094118f, 0.984707594f, 0.513448119f,
    -6.10094118f, 0.984707594f, 0.513448119f
    },
    .v_data = {
    -9.03788853f, 0.762476563f, 0.009573346f, -8.70020676f, 0.662435234f, 0.00888033118f, -8.3719244f, 0.562348604f,
    0.00803615153f, -8.05195427f, 0.461780548f, 0.00701152813f, -7.73927879f, 0.360270858f, 0.00576994382f, -7.43293715f,
    0.257322878f, 0.00426540663f, -7.13200808f, 0.15238905f, 0.00243935478f, -6.8355937f, 0.0448525958f, 0.000216308908f,
    -6.54280424f, -0.0659960359f, -0.00250234338f, -6.25274181f, -0.180990368f, -0.00584741915f, -5.96447706f, -0.301130295f,
    -0.00999548752f, -5.67702961f, -0.427641422f, -0.0151896244f, -5.38933516f, -0.562060237f, -0.0217721723f, -5.10020733f,
    -0.706360102f, -0.0302382559f, -4.8082819f, -0.863144875f, -0.0413267612f, -4.51194096f, -1.03595698f, -0.0561826117f,
    -4.4744935f, -1.05891335f, -0.0583860241f, -4.4369421f, -1.08220708f, -0.0606804006f, -4.39928246f, -1.10585058f,
    -0.0630707368f, -4.3615098f, -1.12985671f, -0.0655623823f, -4.32361937f, -1.15423918f, -0.0681610852f, -4.28566027f,
    -1.17779362f, -0.0444950759f, -4.24853563f, -1.18062198f, 0.341419488f, -4.21253157f, -1.15783703f, 0.90883714f,
    -4.21253157f, -1.15783703f, 0.90883714f
    }
};

#define NTC_THERM_USE_SPM 1
#ifdef NTC_THERM_USE_SPM
static ntc_therm_Context g_spm_ntc_therm_ctx COMPACTLUT_ONCHIP_ATTR COMPACTLUT_ALIGN32;

#include <string.h>
static inline void init_ntc_therm_spm(void)
{
    memcpy(&g_spm_ntc_therm_ctx, &k_flash_ntc_therm_ctx, sizeof(g_spm_ntc_therm_ctx));
}
#endif

static inline float eval_ntc_therm_ctx(const ntc_therm_Context * restrict ctx, float x, float y)
{
    if (x < ctx->x_min) x = ctx->x_min;
    else if (x > ctx->x_max) x = ctx->x_max;
    if (y < ctx->y_min) y = ctx->y_min;
    else if (y > ctx->y_max) y = ctx->y_max;

    float xi1 = (x - ctx->x_min) * ctx->inv_dx;
    float xi2 = (y - ctx->y_min) * ctx->inv_dy;
    uint32_t iu = (uint32_t)xi1;
    float tu = xi1 - (float)iu;
    uint32_t iv = (uint32_t)xi2;
    float tv = xi2 - (float)iv;
    uint32_t b1 = iu >> 4U, r1 = iu & 15U;
    uint32_t b2 = iv >> 3U, r2 = iv & 7U;
    const BlockMeta *mu = &ctx->u_root[b1], *mv = &ctx->v_root[b2];
    uint32_t um = mu->packed, vm = mv->packed;
    uint32_t u_shift = (um >> 16) & 0xFFU, v_shift = (vm >> 16) & 0xFFU;
    uint32_t u_index = (um & 0xFFFFU) + ((r1 >> u_shift) * 3U);
    uint32_t v_index = (vm & 0xFFFFU) + ((r2 >> v_shift) * 3U);
    tu = (xi1 - (float)(iu & ~((uint32_t)(um >> 24)))) * mu->inv_stride;
    tv = (xi2 - (float)(iv & ~((uint32_t)(vm >> 24)))) * mv->inv_stride;
    const float *u_base = &ctx->u_data[u_index];
    const float *v_base = &ctx->v_data[v_index];
    float u0 = u_base[0] + tu * (u_base[3U] - u_base[0]);
    float v0 = v_base[0] + tv * (v_base[3U] - v_base[0]);
    float acc = u0 * v0;
    float u1 = u_base[1] + tu * (u_base[3U + 1] - u_base[1]);
    float v1 = v_base[1] + tv * (v_base[3U + 1] - v_base[1]);
    acc += u1 * v1;
    float u2 = u_base[2] + tu * (u_base[3U + 2] - u_base[2]);
    float v2 = v_base[2] + tv * (v_base[3U + 2] - v_base[2]);
    acc += u2 * v2;
    return acc;
}

#define eval_ntc_therm(x, y) eval_ntc_therm_ctx(&k_flash_ntc_therm_ctx, (x), (y))
#ifdef NTC_THERM_USE_SPM
#define eval_ntc_therm_spm(x, y) eval_ntc_therm_ctx(&g_spm_ntc_therm_ctx, (x), (y))
#endif
#endif /* NTC_THERM_H */
