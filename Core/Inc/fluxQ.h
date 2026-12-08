/* Auto-generated header-only CompactLUT unit: fluxQ (R=3,K=(6,5),dya) */
#ifndef FLUXQ_H
#define FLUXQ_H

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
    BlockMeta v_root[5];
    float u_data[102];
    float v_data[48];
} fluxQ_Context;

static const fluxQ_Context k_flash_fluxQ_ctx COMPACTLUT_OFFCHIP_ATTR COMPACTLUT_ALIGN32 = {
    .x_min = (0.0f),
    .x_max = (150.0f),
    .y_min = (-150.0f),
    .y_max = (0.0f),
    .inv_dx = 0.853333333f,
    .inv_dy = 0.853333333f,
    .u_root = {
        { 50462720U, 0.25f },
        { 50462768U, 0.25f },
        { 96U, 1.0f }
    },
    .v_root = {
        { 117637120U, 0.125f },
        { 117637132U, 0.125f },
        { 117637144U, 0.125f },
        { 251920420U, 0.0625f },
        { 42U, 1.0f }
    },
    .u_data = {
    -0.0112192668f, -0.0521885455f, -0.0477200039f, -0.0433370061f, -0.0350902639f, -0.0421172641f, -0.07520096f, -0.018286217f,
    -0.0363103487f, -0.106624246f, -0.0022135058f, -0.0305161849f, -0.137433246f, 0.0127335433f, -0.0249333549f, -0.167472199f,
    0.0262202173f, -0.0197289996f, -0.196606591f, 0.0379828289f, -0.0150301568f, -0.224725246f, 0.0478342436f, -0.0109199891f,
    -0.251741081f, 0.0556638278f, -0.0074386145f, -0.277590662f, 0.0614326037f, -0.00458761305f, -0.302232951f, 0.0651649311f,
    -0.00233697053f, -0.325647265f, 0.066937916f, -0.000633197546f, -0.347830683f, 0.0668698996f, 0.000592486176f, -0.368795574f,
    0.0651089996f, 0.00141671684f, -0.388566673f, 0.0618225075f, 0.00191780145f, -0.407178581f, 0.0571876094f, 0.00217099255f,
    -0.424673349f, 0.0513837561f, 0.00224521314f, -0.441098481f, 0.0445865914f, 0.00220107753f, -0.456504881f, 0.0369635038f,
    0.00208997307f, -0.470945626f, 0.0286705326f, 0.00195395178f, -0.48447445f, 0.0198504515f, 0.0018261876f, -0.497144938f,
    0.0106318044f, 0.00173179223f, -0.509009719f, 0.00112866366f, 0.00168882287f, -0.520119786f, -0.00855906215f, 0.0017093576f,
    -0.530524313f, -0.0183449499f, 0.00180055317f, -0.540270209f, -0.0281551294f, 0.00196562777f, -0.54940182f, -0.037927229f,
    0.00220474042f, -0.557961226f, -0.0476092286f, 0.00251574977f, -0.565987885f, -0.0571583435f, 0.00289485464f, -0.573518693f,
    -0.0665399134f, 0.00333712017f, -0.580588222f, -0.0757263824f, 0.00383689976f, -0.587228656f, -0.0846963301f, 0.00438816845f,
    -0.593469858f, -0.0934336036f, 0.00498477696f, -0.593469858f, -0.0934336036f, 0.00498477696f
    },
    .v_data = {
    -0.444946229f, 0.0548181236f, 0.0469323397f, -0.445105374f, 0.0566329435f, 0.0274833068f, -0.444295973f, 0.0555972345f,
    0.0118035246f, -0.44255048f, 0.0518705323f, -0.000118233271f, -0.439919949f, 0.0457129851f, -0.00848181732f, -0.436470658f,
    0.0374608301f, -0.0136387721f, -0.432280183f, 0.0274981074f, -0.0160443559f, -0.427433372f, 0.0162284207f, -0.016207315f,
    -0.422018558f, 0.00404985854f, -0.0146446805f, -0.416123927f, -0.0086649321f, -0.0118461875f, -0.409835011f, -0.021582745f,
    -0.00825003535f, -0.403232455f, -0.034417998f, -0.004229452f, -0.396390706f, -0.0469359197f, -8.81817905e-05f, -0.382251769f,
    -0.0703277588f, 0.00767277367f, -0.367868245f, -0.090809539f, 0.0138284778f, -0.367868245f, -0.090809539f, 0.0138284778f
    }
};

#define FLUXQ_USE_SPM 1
#ifdef FLUXQ_USE_SPM
static fluxQ_Context g_spm_fluxQ_ctx COMPACTLUT_ONCHIP_ATTR COMPACTLUT_ALIGN32;

#include <string.h>
static inline void init_fluxQ_spm(void)
{
    memcpy(&g_spm_fluxQ_ctx, &k_flash_fluxQ_ctx, sizeof(g_spm_fluxQ_ctx));
}
#endif

static inline float eval_fluxQ_ctx(const fluxQ_Context * restrict ctx, float x, float y)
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

#define eval_fluxQ(x, y) eval_fluxQ_ctx(&k_flash_fluxQ_ctx, (x), (y))
#ifdef FLUXQ_USE_SPM
#define eval_fluxQ_spm(x, y) eval_fluxQ_ctx(&g_spm_fluxQ_ctx, (x), (y))
#endif
#endif /* FLUXQ_H */
