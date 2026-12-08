/* Auto-generated header-only CompactLUT unit: fluxD (R=3,K=(5,4),dya) */
#ifndef FLUXD_H
#define FLUXD_H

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
    BlockMeta u_root[5];
    BlockMeta v_root[9];
    float u_data[54];
    float v_data[60];
} fluxD_Context;

static const fluxD_Context k_flash_fluxD_ctx COMPACTLUT_OFFCHIP_ATTR COMPACTLUT_ALIGN32 = {
    .x_min = (0.0f),
    .x_max = (150.0f),
    .y_min = (-150.0f),
    .y_max = (0.0f),
    .inv_dx = 0.853333333f,
    .inv_dy = 0.853333333f,
    .u_root = {
        { 50462720U, 0.25f },
        { 117637144U, 0.125f },
        { 251920420U, 0.0625f },
        { 251920426U, 0.0625f },
        { 48U, 1.0f }
    },
    .v_root = {
        { 117637120U, 0.125f },
        { 117637126U, 0.125f },
        { 117637132U, 0.125f },
        { 117637138U, 0.125f },
        { 50462744U, 0.25f },
        { 117637156U, 0.125f },
        { 117637162U, 0.125f },
        { 117637168U, 0.125f },
        { 54U, 1.0f }
    },
    .u_data = {
    -0.293745697f, -0.127141908f, -0.0191258602f, -0.2931225f, -0.126699418f, -0.0194116328f, -0.292898118f, -0.125102535f,
    -0.0188338552f, -0.293065995f, -0.122381933f, -0.0174458884f, -0.293612957f, -0.118581399f, -0.0153352693f, -0.29452011f,
    -0.113756321f, -0.0126173524f, -0.295763582f, -0.107971847f, -0.00942760799f, -0.297315806f, -0.101300895f, -0.0059133512f,
    -0.299146593f, -0.0938220546f, -0.00222563813f, -0.303516388f, -0.0767712891f, 0.00508991675f, -0.308618456f, -0.0574871339f,
    0.0114816083f, -0.314214915f, -0.0366130583f, 0.0161792524f, -0.32009998f, -0.0147311985f, 0.0187166501f, -0.332103908f,
    0.0301477443f, 0.0167707466f, -0.343722194f, 0.0742154792f, 0.00632593269f, -0.354501694f, 0.115784943f, -0.0104553159f,
    -0.364275068f, 0.154069379f, -0.0312492028f, -0.364275068f, 0.154069379f, -0.0312492028f
    },
    .v_data = {
    -0.526653409f, -0.155680493f, -0.0278724451f, -0.493597806f, -0.123060487f, -0.0175326392f, -0.460937619f, -0.091121085f,
    -0.00750811771f, -0.428955555f, -0.0604918972f, 0.00143551512f, -0.39790225f, -0.0317089073f, 0.0086904848f, -0.367986977f,
    -0.00518710492f, 0.0138565684f, -0.339372784f, 0.0187915768f, 0.0167546906f, -0.312175483f, 0.0400758907f, 0.0174085181f,
    -0.286466539f, 0.0586317591f, 0.0160039868f, -0.274181575f, 0.0669029653f, 0.0146198459f, -0.262277931f, 0.0745218545f,
    0.0128385024f, -0.250754476f, 0.0815075263f, 0.0107061984f, -0.239608407f, 0.0878822431f, 0.00827015471f, -0.218430296f,
    0.0988995284f, 0.00267401035f, -0.198695898f, 0.107790418f, -0.00359100383f, -0.18034327f, 0.114785023f, -0.0102039613f,
    -0.163301051f, 0.120114036f, -0.0168938115f, -0.147492513f, 0.123999588f, -0.0234433934f, -0.132838637f, 0.126649275f,
    -0.0296879448f, -0.132838637f, 0.126649275f, -0.0296879448f
    }
};

#define FLUXD_USE_SPM 1
#ifdef FLUXD_USE_SPM
static fluxD_Context g_spm_fluxD_ctx COMPACTLUT_ONCHIP_ATTR COMPACTLUT_ALIGN32;

#include <string.h>
static inline void init_fluxD_spm(void)
{
    memcpy(&g_spm_fluxD_ctx, &k_flash_fluxD_ctx, sizeof(g_spm_fluxD_ctx));
}
#endif

static inline float eval_fluxD_ctx(const fluxD_Context * restrict ctx, float x, float y)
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
    uint32_t b1 = iu >> 5U, r1 = iu & 31U;
    uint32_t b2 = iv >> 4U, r2 = iv & 15U;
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

#define eval_fluxD(x, y) eval_fluxD_ctx(&k_flash_fluxD_ctx, (x), (y))
#ifdef FLUXD_USE_SPM
#define eval_fluxD_spm(x, y) eval_fluxD_ctx(&g_spm_fluxD_ctx, (x), (y))
#endif
#endif /* FLUXD_H */
