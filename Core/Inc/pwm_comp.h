/* Auto-generated header-only CompactLUT unit: pwm_comp (R=2,K=(6,4),dya) */
#ifndef PWM_COMP_H
#define PWM_COMP_H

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
    float u_data[20];
    float v_data[92];
} pwm_comp_Context;

static const pwm_comp_Context k_flash_pwm_comp_ctx COMPACTLUT_OFFCHIP_ATTR COMPACTLUT_ALIGN32 = {
    .x_min = (200.0f),
    .x_max = (400.0f),
    .y_min = (-150.0f),
    .y_max = (150.0f),
    .inv_dx = 0.64f,
    .inv_dy = 0.426666667f,
    .u_root = {
        { 251920384U, 0.0625f },
        { 251920392U, 0.0625f },
        { 16U, 1.0f }
    },
    .v_root = {
        { 251920384U, 0.0625f },
        { 251920386U, 0.0625f },
        { 50462724U, 0.25f },
        { 12U, 1.0f },
        { 44U, 1.0f },
        { 50462796U, 0.25f },
        { 251920468U, 0.0625f },
        { 251920470U, 0.0625f },
        { 88U, 1.0f }
    },
    .u_data = {
    -2.90601039f, -0.679718018f, -3.20290232f, -0.5859676f, -3.49884486f, -0.462493688f, -3.79380822f, -0.311484098f,
    -4.08776665f, -0.135103166f, -4.38069677f, 0.064541541f, -4.67257786f, 0.285421461f, -4.96339083f, 0.525601447f,
    -5.25311947f, 0.783248067f, -5.25311947f, 0.783248067f
    },
    .v_data = {
    4.45906258f, 0.1833691f, 4.35189772f, 0.0163019039f, 4.24473286f, -0.150761962f, 4.21793938f, -0.192507759f,
    4.19112968f, -0.23412098f, 4.16419506f, -0.274770558f, 4.13625097f, -0.308517128f, 4.12864494f, -0.313074082f,
    4.12040663f, -0.313969672f, 4.11109066f, -0.308986723f, 4.09993553f, -0.294633895f, 4.08563519f, -0.265494645f,
    4.06595039f, -0.21334818f, 4.03704834f, -0.126137018f, 3.99239373f, 0.0128428666f, 3.92095065f, 0.224391341f,
    3.80442882f, 0.528695464f, 3.61356783f, 0.930765748f, 3.3045578f, 1.38779902f, 2.81976628f, 1.75789225f,
    2.10244107f, 1.77319789f, 1.13669562f, 1.164469f, 0.0f, 0.0f, -1.13669562f, -1.164469f,
    -2.10244107f, -1.77319789f, -2.81976628f, -1.75789225f, -3.3045578f, -1.38779902f, -3.61356783f, -0.930765748f,
    -3.80442882f, -0.528695464f, -3.92095065f, -0.224391341f, -3.99239373f, -0.0128428666f, -4.03704834f, 0.126137018f,
    -4.06595039f, 0.21334818f, -4.08563519f, 0.265494645f, -4.09993553f, 0.294633895f, -4.11109066f, 0.308986723f,
    -4.12040663f, 0.313969672f, -4.12864494f, 0.313074082f, -4.13625097f, 0.308517128f, -4.16419506f, 0.274770558f,
    -4.19112968f, 0.23412098f, -4.21793938f, 0.192507759f, -4.24473286f, 0.150761962f, -4.35189772f, -0.0163019039f,
    -4.45906258f, -0.1833691f, -4.45906258f, -0.1833691f
    }
};

#define PWM_COMP_USE_SPM 1
#ifdef PWM_COMP_USE_SPM
static pwm_comp_Context g_spm_pwm_comp_ctx COMPACTLUT_ONCHIP_ATTR COMPACTLUT_ALIGN32;

#include <string.h>
static inline void init_pwm_comp_spm(void)
{
    memcpy(&g_spm_pwm_comp_ctx, &k_flash_pwm_comp_ctx, sizeof(g_spm_pwm_comp_ctx));
}
#endif

static inline float eval_pwm_comp_ctx(const pwm_comp_Context * restrict ctx, float x, float y)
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

#define eval_pwm_comp(x, y) eval_pwm_comp_ctx(&k_flash_pwm_comp_ctx, (x), (y))
#ifdef PWM_COMP_USE_SPM
#define eval_pwm_comp_spm(x, y) eval_pwm_comp_ctx(&g_spm_pwm_comp_ctx, (x), (y))
#endif
#endif /* PWM_COMP_H */
