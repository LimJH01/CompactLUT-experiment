/* Auto-generated header-only CompactLUT unit: fluxD_pass1_pass2 (R=3,K=(4,5),dya) */
#ifndef FLUXD_PASS1_PASS2_H
#define FLUXD_PASS1_PASS2_H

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
    BlockMeta v_root[3];
    float u_data[54];
    float v_data[54];
} fluxD_pass1_pass2_Context;

static const fluxD_pass1_pass2_Context k_flash_fluxD_pass1_pass2_ctx COMPACTLUT_OFFCHIP_ATTR COMPACTLUT_ALIGN32 = {
    .x_min = (0.0f),
    .x_max = (150.0f),
    .y_min = (-150.0f),
    .y_max = (0.0f),
    .inv_dx = 0.426666667f,
    .inv_dy = 0.426666667f,
    .u_root = {
        { 16842752U, 0.5f },
        { 50462744U, 0.25f },
        { 117637156U, 0.125f },
        { 117637162U, 0.125f },
        { 48U, 1.0f }
    },
    .v_root = {
        { 50462720U, 0.25f },
        { 50462744U, 0.25f },
        { 48U, 1.0f }
    },
    .u_data = {
    -0.294273943f, -0.127304062f, -0.0191013869f, -0.293649703f, -0.126862854f, -0.0193908568f, -0.293421149f, -0.125266746f,
    -0.0188137591f, -0.293581754f, -0.122546405f, -0.0174234919f, -0.294118613f, -0.1187457f, -0.0153077068f, -0.295012921f,
    -0.113920078f, -0.0125819454f, -0.296241164f, -0.108134814f, -0.00938193221f, -0.297776014f, -0.101462923f, -0.00585527578f,
    -0.299587488f, -0.0939830989f, -0.00215335935f, -0.303914189f, -0.0769306347f, 0.00519466121f, -0.308968961f, -0.0576456115f,
    0.0116220228f, -0.314515889f, -0.0367717743f, 0.0163561534f, -0.320350736f, -0.0148912771f, 0.018928891f, -0.332256734f,
    0.0299824048f, 0.0170447063f, -0.34378475f, 0.0740433633f, 0.00664471928f, -0.354483724f, 0.115606405f, -0.0101100132f,
    -0.364186466f, 0.153885782f, -0.0308939423f, -0.364186466f, 0.153885782f, -0.0308939423f
    },
    .v_data = {
    -0.526215076f, -0.154372618f, -0.0274075251f, -0.493193626f, -0.121847339f, -0.0171251427f, -0.460567027f, -0.0900002494f,
    -0.00715430686f, -0.428617984f, -0.0594598129f, 0.00174115016f, -0.397597075f, -0.0307610929f, 0.00895459205f, -0.367713511f,
    -0.00431836676f, 0.0140862232f, -0.339130104f, 0.0195868928f, 0.0169567354f, -0.311962634f, 0.0408036709f, 0.0175890364f,
    -0.286282361f, 0.0592979155f, 0.0161679592f, -0.262121081f, 0.0751321316f, 0.0129896626f, -0.239477456f, 0.088442117f,
    0.00841100048f, -0.218323648f, 0.0994140506f, 0.00280593731f, -0.198611915f, 0.1082642f, -0.00346749346f, -0.180280253f,
    0.115222201f, -0.0100890296f, -0.163257301f, 0.12051826f, -0.0167880543f, -0.147466376f, 0.124374047f, -0.023347646f,
    -0.132828504f, 0.126996726f, -0.0296031162f, -0.132828504f, 0.126996726f, -0.0296031162f
    }
};

#define FLUXD_PASS1_PASS2_USE_SPM 1
#ifdef FLUXD_PASS1_PASS2_USE_SPM
static fluxD_pass1_pass2_Context g_spm_fluxD_pass1_pass2_ctx COMPACTLUT_ONCHIP_ATTR COMPACTLUT_ALIGN32;

#include <string.h>
static inline void init_fluxD_pass1_pass2_spm(void)
{
    memcpy(&g_spm_fluxD_pass1_pass2_ctx, &k_flash_fluxD_pass1_pass2_ctx, sizeof(g_spm_fluxD_pass1_pass2_ctx));
}
#endif

static inline float eval_fluxD_pass1_pass2_ctx(const fluxD_pass1_pass2_Context * restrict ctx, float x, float y)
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
    uint32_t b2 = iv >> 5U, r2 = iv & 31U;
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

#define eval_fluxD_pass1_pass2(x, y) eval_fluxD_pass1_pass2_ctx(&k_flash_fluxD_pass1_pass2_ctx, (x), (y))
#ifdef FLUXD_PASS1_PASS2_USE_SPM
#define eval_fluxD_pass1_pass2_spm(x, y) eval_fluxD_pass1_pass2_ctx(&g_spm_fluxD_pass1_pass2_ctx, (x), (y))
#endif
#endif /* FLUXD_PASS1_PASS2_H */
