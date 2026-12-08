/* Auto-generated header-only CompactLUT unit: torque_mtpa (R=2,K=(6,4),dya) */
#ifndef TORQUE_MTPA_H
#define TORQUE_MTPA_H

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
    BlockMeta u_root[3];
    BlockMeta v_root[9];
    float u_data[12];
    float v_data[42];
} torque_mtpa_Context;

static const torque_mtpa_Context k_flash_torque_mtpa_ctx COMPACTLUT_OFFCHIP_ATTR COMPACTLUT_ALIGN32 = {
    .x_min = (200.0f),
    .x_max = (400.0f),
    .y_min = (0.0f),
    .y_max = (200.0f),
    .inv_dx = 0.64f,
    .inv_dy = 0.64f,
    .u_root = {
        { 520421376U, 0.03125f },
        { 520421380U, 0.03125f },
        { 8U, 1.0f }
    },
    .v_root = {
        { 16842752U, 0.5f },
        { 50462736U, 0.25f },
        { 117637144U, 0.125f },
        { 251920412U, 0.0625f },
        { 251920414U, 0.0625f },
        { 251920416U, 0.0625f },
        { 251920418U, 0.0625f },
        { 251920420U, 0.0625f },
        { 38U, 1.0f }
    },
    .u_data = {
    -9.04818439f, -2.43061519f, -8.47925472f, -1.13850939f, -7.92418146f, 0.130913243f, -7.38058996f, 1.38191843f,
    -6.84620523f, 2.61833858f, -6.84620523f, 2.61833858f
    },
    .v_data = {
    1.66599667f, 3.03720832f, 1.6727649f, 3.03122139f, 1.70480502f, 3.00431681f, 1.7610625f, 2.95817852f,
    1.83981752f, 2.89542031f, 1.93890154f, 2.81913924f, 2.05592418f, 2.73249698f, 2.1884675f, 2.63841009f,
    2.33422709f, 2.53938174f, 2.65721965f, 2.3341732f, 3.01099539f, 2.12804246f, 3.38538694f, 1.92694592f,
    3.77328134f, 1.73361731f, 4.57168818f, 1.37312984f, 5.38335609f, 1.04575419f, 7.01139164f, 0.470745295f,
    8.62872601f, -0.0277582034f, 10.2337055f, -0.474978358f, 11.8298464f, -0.886754334f, 13.4207373f, -1.27312064f,
    13.4207373f, -1.27312064f
    }
};

#define TORQUE_MTPA_USE_SPM 1
#ifdef TORQUE_MTPA_USE_SPM
static torque_mtpa_Context g_spm_torque_mtpa_ctx COMPACTLUT_ONCHIP_ATTR COMPACTLUT_ALIGN32;

#include <string.h>
static inline void init_torque_mtpa_spm(void)
{
    memcpy(&g_spm_torque_mtpa_ctx, &k_flash_torque_mtpa_ctx, sizeof(g_spm_torque_mtpa_ctx));
}
#endif

static inline float eval_torque_mtpa_ctx(const torque_mtpa_Context * restrict ctx, float x, float y)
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
    uint32_t b1 = iu >> 6U, r1 = iu & 63U;
    uint32_t b2 = iv >> 4U, r2 = iv & 15U;
    const BlockMeta *mu = &ctx->u_root[b1], *mv = &ctx->v_root[b2];
    uint32_t um = mu->packed, vm = mv->packed;
    uint32_t u_shift = (um >> 16) & 0xFFU, v_shift = (vm >> 16) & 0xFFU;
    uint32_t u_index = (um & 0xFFFFU) + ((r1 >> u_shift) * 2U);
    uint32_t v_index = (vm & 0xFFFFU) + ((r2 >> v_shift) * 2U);
    tu = (xi1 - (float)(iu & ~((uint32_t)(um >> 24)))) * mu->inv_stride;
    tv = (xi2 - (float)(iv & ~((uint32_t)(vm >> 24)))) * mv->inv_stride;
    const float *u_base = &ctx->u_data[u_index];
    const float *v_base = &ctx->v_data[v_index];
    float u0 = u_base[0] + tu * (u_base[2U] - u_base[0]);
    float v0 = v_base[0] + tv * (v_base[2U] - v_base[0]);
    float acc = u0 * v0;
    float u1 = u_base[1] + tu * (u_base[2U + 1] - u_base[1]);
    float v1 = v_base[1] + tv * (v_base[2U + 1] - v_base[1]);
    acc += u1 * v1;
    return acc;
}

#define eval_torque_mtpa(x, y) eval_torque_mtpa_ctx(&k_flash_torque_mtpa_ctx, (x), (y))
#ifdef TORQUE_MTPA_USE_SPM
#define eval_torque_mtpa_spm(x, y) eval_torque_mtpa_ctx(&g_spm_torque_mtpa_ctx, (x), (y))
#endif
#endif /* TORQUE_MTPA_H */
