/* Auto-generated header-only CompactLUT unit: inv_loss (R=2,K=(6,4),dya) */
#ifndef INV_LOSS_H
#define INV_LOSS_H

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
    float u_data[16];
    float v_data[48];
} inv_loss_Context;

static const inv_loss_Context k_flash_inv_loss_ctx COMPACTLUT_OFFCHIP_ATTR COMPACTLUT_ALIGN32 = {
    .x_min = (200.0f),
    .x_max = (400.0f),
    .y_min = (0.0f),
    .y_max = (106.066017f),
    .inv_dx = 0.64f,
    .inv_dy = 1.20679557f,
    .u_root = {
        { 251920384U, 0.0625f },
        { 520421384U, 0.03125f },
        { 12U, 1.0f }
    },
    .v_root = {
        { 16842752U, 0.5f },
        { 117637136U, 0.125f },
        { 117637140U, 0.125f },
        { 117637144U, 0.125f },
        { 117637148U, 0.125f },
        { 117637152U, 0.125f },
        { 117637156U, 0.125f },
        { 117637160U, 0.125f },
        { 44U, 1.0f }
    },
    .u_data = {
    17.6813679f, 2.22472835f, 18.4711208f, 1.62459266f, 19.3329983f, 1.07193875f, 20.2473297f, 0.553816855f,
    21.2010021f, 0.0615940988f, 23.192646f, -0.86735332f, 25.2615643f, -1.74542749f, 25.2615643f, -1.74542749f
    },
    .v_data = {
    1.76200418e-15f, 7.70333707e-14f, 0.310034454f, 0.0612820275f, 0.673690677f, 0.0507264473f, 1.06421423f, 0.0120478673f,
    1.47461665f, -0.0433356427f, 1.90133321f, -0.10959924f, 2.34215832f, -0.183139116f, 2.79557776f, -0.261481702f,
    3.26048183f, -0.342813283f, 5.22024536f, -0.674015045f, 7.31803226f, -0.978323936f, 9.53554058f, -1.22583699f,
    11.8614473f, -1.39805329f, 14.287981f, -1.48227417f, 16.8094425f, -1.46918881f, 19.4214573f, -1.35164893f,
    22.1205521f, -1.12397718f, 24.9038906f, -0.781545162f, 27.7691174f, -0.320499897f, 30.7142353f, 0.262420177f,
    33.7375336f, 0.970015407f, 36.8375168f, 1.80471861f, 40.0128822f, 2.76866508f, 40.0128822f, 2.76866508f
    }
};

#define INV_LOSS_USE_SPM 1
#ifdef INV_LOSS_USE_SPM
static inv_loss_Context g_spm_inv_loss_ctx COMPACTLUT_ONCHIP_ATTR COMPACTLUT_ALIGN32;

#include <string.h>
static inline void init_inv_loss_spm(void)
{
    memcpy(&g_spm_inv_loss_ctx, &k_flash_inv_loss_ctx, sizeof(g_spm_inv_loss_ctx));
}
#endif

static inline float eval_inv_loss_ctx(const inv_loss_Context * restrict ctx, float x, float y)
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

#define eval_inv_loss(x, y) eval_inv_loss_ctx(&k_flash_inv_loss_ctx, (x), (y))
#ifdef INV_LOSS_USE_SPM
#define eval_inv_loss_spm(x, y) eval_inv_loss_ctx(&g_spm_inv_loss_ctx, (x), (y))
#endif
#endif /* INV_LOSS_H */
