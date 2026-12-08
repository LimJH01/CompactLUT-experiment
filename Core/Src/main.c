/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : STM32G474RE 10-LUT (129x129) Pass2-SPM-16K (0/8/2) Benchmark
  *                   - Fair 16.0 KiB SPM baseline under 128/16 KiB budget:
  *                     8 Pass 2 (dya) in CCM SRAM (SPM, ~12.8 KiB <= 16.0 KiB)
  *                     + fw_limit (Pass 2, Flash) + diagnosis (raw, Flash)
  *                   - Harness unified with Row 1/2/3/5 (1,589 cyc hyperperiod dummy)
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* ============================================================================
 * 1) 헤더 파일명 선택 스위치 (Core/Inc/ 에 배치된 Pass 2 헤더 파일명에 맞춰 설정):
 *    - 1U: ntc_therm.h, torque_mtpa.h, shock_diag.h
 *    - 0U: thermal.h,   low_freq.h,    diagnosis.h
 * 2) UART 출력 테이블명 선택 스위치:
 *    - 1U: 논문 표기 통일 (thermal, low_freq, diagnosis)
 *    - 0U: 헤더 파일명 그대로 출력 (ntc_therm, torque_mtpa, shock_diag)
 * ============================================================================ */
#define USE_NEW_HEADER_NAMES  1U
#define PRINT_PAPER_NAMES     1U

/* 10종 129x129 Pass 2 헤더 (fw_limit & diagnosis는 Flash 실행, 나머지 8종은 SPM 실행 -> 0/8/2) */
#include "fluxD.h"        /* slot 0: w=20, dya, SPM   */
#include "fluxQ.h"        /* slot 1: w=20, dya, SPM   */
#include "cogging_trq.h"  /* slot 2: w=20, dya, SPM   */
#include "pwm_comp.h"     /* slot 3: w=20, dya, SPM   */
#include "fw_limit.h"     /* slot 4: w=2,  dya, Flash (16K SPM 초과 회피용 Flash 배치) */
#include "inv_loss.h"     /* slot 5: w=2,  dya, SPM   */
#include "eff_map.h"      /* slot 7: w=1,  dya, SPM   */

#if (USE_NEW_HEADER_NAMES == 1U)
#include "ntc_therm.h"    /* slot 6: w=1,  dya, SPM   */
#include "torque_mtpa.h"  /* slot 8: w=1,  dya, SPM   */
#include "shock_diag.h"   /* slot 9: w=1,  raw, Flash (반례 격리) */

#define LUT6_FLASH_CTX    k_flash_ntc_therm_ctx
#define LUT6_SPM_CTX      g_spm_ntc_therm_ctx
#define LUT6_INIT_SPM()   init_ntc_therm_spm()
#define LUT8_FLASH_CTX    k_flash_torque_mtpa_ctx
#define LUT8_SPM_CTX      g_spm_torque_mtpa_ctx
#define LUT8_INIT_SPM()   init_torque_mtpa_spm()
#define LUT9_FLASH_CTX    k_flash_shock_diag_raw_ctx

#if (PRINT_PAPER_NAMES == 1U)
#define LUT6_NAME         "thermal"
#define LUT8_NAME         "low_freq"
#define LUT9_NAME         "diagnosis"
#else
#define LUT6_NAME         "ntc_therm"
#define LUT8_NAME         "torque_mtpa"
#define LUT9_NAME         "shock_diag"
#endif

#else
#include "thermal.h"      /* slot 6: w=1,  dya, SPM   */
#include "low_freq.h"     /* slot 8: w=1,  dya, SPM   */
#include "diagnosis.h"    /* slot 9: w=1,  raw, Flash (반례 격리) */

#define LUT6_FLASH_CTX    k_flash_thermal_ctx
#define LUT6_SPM_CTX      g_spm_thermal_ctx
#define LUT6_INIT_SPM()   init_thermal_spm()
#define LUT8_FLASH_CTX    k_flash_low_freq_ctx
#define LUT8_SPM_CTX      g_spm_low_freq_ctx
#define LUT8_INIT_SPM()   init_low_freq_spm()
#define LUT9_FLASH_CTX    k_flash_diagnosis_raw_ctx

#define LUT6_NAME         "thermal"
#define LUT8_NAME         "low_freq"
#define LUT9_NAME         "diagnosis"
#endif
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct {
    float x;
    float y;
} Coord2D;

typedef struct {
    float x_min;
    float x_max;
    float y_min;
    float y_max;
    float dx;
    float dy;
} DomainSpec;

typedef float (*Eval2DFn)(float, float);

typedef struct {
    const char *name;
    uint32_t    w_calls;
    const char *mode_str;
    bool        in_spm;
    uint32_t    slot_idx;
    uintptr_t   flash_addr;
    uintptr_t   spm_addr;
    uint32_t    ctx_bytes;
} TableBenchDesc;

typedef struct {
    uint32_t avg_x100;
    uint32_t min_c;
    uint32_t max_c;
    uint32_t jit_c;
    uint32_t wcet_c;
    uint32_t wcet_mean_x100;
} TableBenchResult;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define NUM_LUTS          10U
#define GRID_CELLS        128U
#define N_AVG_SAMPLES     10000U
#define N_HYPER_RUNS      1000U
#define N_WARMUP_SINGLE   32U
#define N_WARMUP_COLD     2U
#define N_WARMUP_HYPER    16U
#define COORD_BUF_LEN     512U
#define ROM_BUDGET_BYTES  (128U * 1024U)
#define SPM_BUDGET_BYTES  (16U * 1024U)
#define ALIGN32_UP(sz)    (((uint32_t)(sz) + 31U) & ~31U)
/* USER CODE END PD */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef hlpuart1;

/* USER CODE BEGIN PV */
static Coord2D g_coords_rand[NUM_LUTS][COORD_BUF_LEN];

static const DomainSpec k_domains[NUM_LUTS] = {
    [0] = {   0.0f,  150.0f, -150.0f,    0.0f,       150.0f / 128.0f,        150.0f / 128.0f }, /* fluxD       */
    [1] = {   0.0f,  150.0f, -150.0f,    0.0f,       150.0f / 128.0f,        150.0f / 128.0f }, /* fluxQ       */
    [2] = {   0.0f,  150.0f,    0.0f,    6.2831853f, 150.0f / 128.0f,  6.2831853f / 128.0f },   /* cogging_trq */
    [3] = { 200.0f,  400.0f, -150.0f,  150.0f,       200.0f / 128.0f,        300.0f / 128.0f }, /* pwm_comp    */
    [4] = { 200.0f,  400.0f,    0.0f, 1000.0f,       200.0f / 128.0f,       1000.0f / 128.0f }, /* fw_limit    */
    [5] = { 200.0f,  400.0f,    0.0f,  106.0660172f, 200.0f / 128.0f, 106.0660172f / 128.0f },  /* inv_loss    */
    [6] = {  20.0f,   80.0f,   20.0f,  160.0f,        60.0f / 128.0f,        140.0f / 128.0f }, /* thermal     */
    [7] = {   0.0f, 1000.0f,    0.0f,  200.0f,      1000.0f / 128.0f,        200.0f / 128.0f }, /* eff_map     */
    [8] = { 200.0f,  400.0f,    0.0f,  200.0f,       200.0f / 128.0f,        200.0f / 128.0f }, /* low_freq    */
    [9] = {   0.0f,  150.0f, -150.0f,    0.0f,       150.0f / 128.0f,        150.0f / 128.0f }  /* diagnosis   */
};

static volatile float g_sink = 0.0f;
static TableBenchResult g_results[NUM_LUTS];
/* USER CODE END PV */

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_LPUART1_UART_Init(void);

/* USER CODE BEGIN 0 */
static void uart_printf(const char *fmt, ...)
{
    char buf[256];
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    if (len > 0) {
        if (len >= (int)sizeof(buf)) {
            len = (int)sizeof(buf) - 1;
        }
        HAL_UART_Transmit(&hlpuart1, (uint8_t *)buf, (uint16_t)len, HAL_MAX_DELAY);
    }
}

static void dwt_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    __DSB();
    DWT->CYCCNT = 0U;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    __DSB();
    __ISB();
}

static void flash_art_enable_all(void)
{
    FLASH->ACR &= ~(FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN);
    (void)FLASH->ACR;
    __DSB();

    FLASH->ACR |= (FLASH_ACR_ICRST | FLASH_ACR_DCRST);
    (void)FLASH->ACR;
    __DSB();

    FLASH->ACR &= ~(FLASH_ACR_ICRST | FLASH_ACR_DCRST);
    (void)FLASH->ACR;
    __DSB();

    FLASH->ACR |= (FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN);
    (void)FLASH->ACR;
    __DSB();
    __ISB();
}

static inline void flash_flush_dcache(void)
{
    FLASH->ACR &= ~FLASH_ACR_DCEN;
    (void)FLASH->ACR;
    __DSB();

    FLASH->ACR |= FLASH_ACR_DCRST;
    (void)FLASH->ACR;
    __DSB();

    FLASH->ACR &= ~FLASH_ACR_DCRST;
    (void)FLASH->ACR;
    __DSB();

    FLASH->ACR |= FLASH_ACR_DCEN;
    (void)FLASH->ACR;
    __DSB();
    __ISB();
}

/* 8종 Pass 2 SPM + fw_limit Pass 2 Flash + diagnosis raw Flash 래퍼 (0/8/2) */
__attribute__((noinline, aligned(32))) static float wrap_fluxD_spm(float x, float y)       { return eval_fluxD_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_fluxQ_spm(float x, float y)       { return eval_fluxQ_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_cogging_trq_spm(float x, float y) { return eval_cogging_trq_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_pwm_comp_spm(float x, float y)    { return eval_pwm_comp_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_fw_limit_flash(float x, float y)  { return eval_fw_limit(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_inv_loss_spm(float x, float y)    { return eval_inv_loss_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_eff_map_spm(float x, float y)     { return eval_eff_map_spm(x, y); }

#if (USE_NEW_HEADER_NAMES == 1U)
__attribute__((noinline, aligned(32))) static float wrap_ntc_therm_spm(float x, float y)   { return eval_ntc_therm_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_torque_mtpa_spm(float x, float y) { return eval_torque_mtpa_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_shock_diag_flash(float x, float y){ return eval_shock_diag(x, y); }

static Eval2DFn volatile g_fn_slots[NUM_LUTS] = {
    wrap_fluxD_spm,
    wrap_fluxQ_spm,
    wrap_cogging_trq_spm,
    wrap_pwm_comp_spm,
    wrap_fw_limit_flash,
    wrap_inv_loss_spm,
    wrap_ntc_therm_spm,
    wrap_eff_map_spm,
    wrap_torque_mtpa_spm,
    wrap_shock_diag_flash
};
#else
__attribute__((noinline, aligned(32))) static float wrap_thermal_spm(float x, float y)     { return eval_thermal_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_low_freq_spm(float x, float y)    { return eval_low_freq_spm(x, y); }
__attribute__((noinline, aligned(32))) static float wrap_diagnosis_flash(float x, float y) { return eval_diagnosis(x, y); }

static Eval2DFn volatile g_fn_slots[NUM_LUTS] = {
    wrap_fluxD_spm,
    wrap_fluxQ_spm,
    wrap_cogging_trq_spm,
    wrap_pwm_comp_spm,
    wrap_fw_limit_flash,
    wrap_inv_loss_spm,
    wrap_thermal_spm,
    wrap_eff_map_spm,
    wrap_low_freq_spm,
    wrap_diagnosis_flash
};
#endif

__attribute__((noinline, aligned(32))) static float dummy_eval_2d(float x, float y)
{
    (void)y;
    return x;
}

static Eval2DFn volatile g_eval_dummy_fn = dummy_eval_2d;

static void init_test_coords(void)
{
    uint32_t rng = 0x9E3779B9UL;

    for (uint32_t t = 0U; t < NUM_LUTS; t++) {
        float span_x = k_domains[t].x_max - k_domains[t].x_min;
        float span_y = k_domains[t].y_max - k_domains[t].y_min;

        for (uint32_t i = 0U; i < COORD_BUF_LEN; i++) {
            rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
            float ux = ((float)(rng & 0xFFFFUL) + 0.5f) / 65536.0f;

            rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
            float uy = ((float)(rng & 0xFFFFUL) + 0.5f) / 65536.0f;

            g_coords_rand[t][i].x = k_domains[t].x_min + ux * span_x;
            g_coords_rand[t][i].y = k_domains[t].y_min + uy * span_y;
        }
    }
}

static uint32_t measure_single_call_overhead(void)
{
    uint32_t min_ovh = 0xFFFFFFFFUL;
    const uint32_t warmup = 16U;
    const uint32_t samples = 256U;

    __disable_irq();
    for (uint32_t i = 0U; i < (warmup + samples); i++) {
        float xi = (float)i;

        __DSB();
        __ISB();
        uint32_t t0 = DWT->CYCCNT;
        Eval2DFn fn = g_eval_dummy_fn;
        float res   = fn(xi, 1.0f);
        g_sink      = res;
        __DSB();
        __ISB();
        uint32_t t1 = DWT->CYCCNT;

        if (i < warmup) {
            continue;
        }

        uint32_t raw = t1 - t0;
        if (raw < min_ovh) {
            min_ovh = raw;
        }
    }
    __enable_irq();

    return min_ovh;
}

static void benchmark_single_lut(const TableBenchDesc *desc, uint32_t ovh,
                                 uint32_t hclk_mhz, TableBenchResult *out)
{
    Eval2DFn volatile *fn_slot = &g_fn_slots[desc->slot_idx];
    const Coord2D     *coords  = g_coords_rand[desc->slot_idx];
    const DomainSpec  *dom     = &k_domains[desc->slot_idx];

    uint32_t min_c   = 0xFFFFFFFFUL;
    uint32_t max_c   = 0U;
    uint32_t max_idx = 0U;
    uint64_t sum_c   = 0ULL;

    __disable_irq();
    for (uint32_t i = 0U; i < (N_WARMUP_SINGLE + N_AVG_SAMPLES); i++) {
        uint32_t c_idx = (i < N_WARMUP_SINGLE) ? i : (i - N_WARMUP_SINGLE);
        Coord2D pt     = coords[c_idx & (COORD_BUF_LEN - 1U)];

        __DSB();
        __ISB();
        uint32_t t0 = DWT->CYCCNT;
        Eval2DFn fn = *fn_slot;
        float res   = fn(pt.x, pt.y);
        g_sink      = res;
        __DSB();
        __ISB();
        uint32_t t1 = DWT->CYCCNT;

        if (i < N_WARMUP_SINGLE) {
            continue;
        }

        uint32_t raw = t1 - t0;
        uint32_t cyc = (raw > ovh) ? (raw - ovh) : 0U;

        if (cyc < min_c) min_c = cyc;
        if (cyc > max_c) {
            max_c   = cyc;
            max_idx = i - N_WARMUP_SINGLE;
        }
        sum_c += cyc;
    }
    __enable_irq();

    uint32_t avg_x100 = (uint32_t)((sum_c * 100ULL) / N_AVG_SAMPLES);
    uint32_t jit_c    = max_c - min_c;

    uint32_t wcet_c      = 0U;
    uint32_t best_c      = 0xFFFFFFFFUL;
    uint32_t worst_ix    = 0U;
    uint32_t worst_iy    = 0U;
    uint64_t cold_sum    = 0ULL;
    uint32_t total_cells = GRID_CELLS * GRID_CELLS;

    __disable_irq();
    for (uint32_t iy = 0U; iy < GRID_CELLS; iy++) {
        float y = dom->y_min + ((float)iy + 0.63f) * dom->dy;
        int32_t ix_start = (iy == 0U) ? -(int32_t)N_WARMUP_COLD : 0;

        for (int32_t ix = ix_start; ix < (int32_t)GRID_CELLS; ix++) {
            uint32_t cx = (ix < 0) ? 0U : (uint32_t)ix;
            float x     = dom->x_min + ((float)cx + 0.37f) * dom->dx;

            flash_flush_dcache();

            __DSB();
            __ISB();
            uint32_t t0 = DWT->CYCCNT;
            Eval2DFn fn = *fn_slot;
            float res   = fn(x, y);
            g_sink      = res;
            __DSB();
            __ISB();
            uint32_t t1 = DWT->CYCCNT;

            if (ix < 0) {
                continue;
            }

            uint32_t raw = t1 - t0;
            uint32_t cyc = (raw > ovh) ? (raw - ovh) : 0U;
            cold_sum += cyc;

            if (cyc < best_c) best_c = cyc;
            if (cyc > wcet_c) {
                wcet_c   = cyc;
                worst_ix = cx;
                worst_iy = iy;
            }
        }
    }
    __enable_irq();

    uint32_t cold_mean_x100 = (uint32_t)((cold_sum * 100ULL) / total_cells);
    uint32_t wcet_ns_x100   = (uint32_t)(((uint64_t)wcet_c * 100000ULL) / hclk_mhz);

    out->avg_x100       = avg_x100;
    out->min_c          = min_c;
    out->max_c          = max_c;
    out->jit_c          = jit_c;
    out->wcet_c         = wcet_c;
    out->wcet_mean_x100 = cold_mean_x100;

    uart_printf("  [%-11s | %-5s] Rand_10k avg=%lu.%02lu, min=%lu, max=%lu(i=%lu), jit=%lu | Cold_DC oWCET=%lu cyc (%lu.%02lu ns, mean=%lu.%02lu, worst=%lu,%lu)\r\n",
                desc->name,
                desc->in_spm ? "SPM" : "Flash",
                (unsigned long)(avg_x100 / 100U), (unsigned long)(avg_x100 % 100U),
                (unsigned long)min_c,
                (unsigned long)max_c,
                (unsigned long)max_idx,
                (unsigned long)jit_c,
                (unsigned long)wcet_c,
                (unsigned long)(wcet_ns_x100 / 100U), (unsigned long)(wcet_ns_x100 % 100U),
                (unsigned long)(cold_mean_x100 / 100U), (unsigned long)(cold_mean_x100 % 100U),
                (unsigned long)worst_ix, (unsigned long)worst_iy);
}

__attribute__((noinline, aligned(32)))
static float run_hyperperiod_once(uint32_t base_idx)
{
    float acc = 0.0f;

    for (uint32_t tick = 0U; tick < 20U; tick++) {
        uint32_t idx = (base_idx + tick) & (COORD_BUF_LEN - 1U);

        /* 20 kHz 전류 루프 (4종 x 20회 = 80회) */
        Coord2D p0 = g_coords_rand[0][idx];
        Coord2D p1 = g_coords_rand[1][idx];
        Coord2D p2 = g_coords_rand[2][idx];
        Coord2D p3 = g_coords_rand[3][idx];
        acc += g_fn_slots[0](p0.x, p0.y);
        acc += g_fn_slots[1](p1.x, p1.y);
        acc += g_fn_slots[2](p2.x, p2.y);
        acc += g_fn_slots[3](p3.x, p3.y);

        /* 2 kHz 속도 루프 (2종 x 2회 = 4회) */
        if ((tick == 0U) || (tick == 10U)) {
            Coord2D p4 = g_coords_rand[4][idx];
            Coord2D p5 = g_coords_rand[5][idx];
            acc += g_fn_slots[4](p4.x, p4.y);
            acc += g_fn_slots[5](p5.x, p5.y);
        }

        /* 1 kHz 진단·열 루프 (4종 x 1회 = 4회) */
        if (tick == 0U) {
            Coord2D p6 = g_coords_rand[6][idx];
            Coord2D p7 = g_coords_rand[7][idx];
            Coord2D p8 = g_coords_rand[8][idx];
            Coord2D p9 = g_coords_rand[9][idx];
            acc += g_fn_slots[6](p6.x, p6.y);
            acc += g_fn_slots[7](p7.x, p7.y);
            acc += g_fn_slots[8](p8.x, p8.y);
            acc += g_fn_slots[9](p9.x, p9.y);
        }
    }
    return acc;
}


__attribute__((noinline, aligned(32)))
static float run_hyperperiod_dummy(uint32_t base_idx)
{
    float acc = 0.0f;

    for (uint32_t tick = 0U; tick < 20U; tick++) {
        uint32_t idx = (base_idx + tick) & (COORD_BUF_LEN - 1U);

        Coord2D p0 = g_coords_rand[0][idx];
        Coord2D p1 = g_coords_rand[1][idx];
        Coord2D p2 = g_coords_rand[2][idx];
        Coord2D p3 = g_coords_rand[3][idx];
        acc += g_eval_dummy_fn(p0.x, p0.y);
        acc += g_eval_dummy_fn(p1.x, p1.y);
        acc += g_eval_dummy_fn(p2.x, p2.y);
        acc += g_eval_dummy_fn(p3.x, p3.y);

        if ((tick == 0U) || (tick == 10U)) {
            Coord2D p4 = g_coords_rand[4][idx];
            Coord2D p5 = g_coords_rand[5][idx];
            acc += g_eval_dummy_fn(p4.x, p4.y);
            acc += g_eval_dummy_fn(p5.x, p5.y);
        }

        if (tick == 0U) {
            Coord2D p6 = g_coords_rand[6][idx];
            Coord2D p7 = g_coords_rand[7][idx];
            Coord2D p8 = g_coords_rand[8][idx];
            Coord2D p9 = g_coords_rand[9][idx];
            acc += g_eval_dummy_fn(p6.x, p6.y);
            acc += g_eval_dummy_fn(p7.x, p7.y);
            acc += g_eval_dummy_fn(p8.x, p8.y);
            acc += g_eval_dummy_fn(p9.x, p9.y);
        }
    }
    return acc;
}

static uint32_t measure_hyperperiod_overhead(void)
{
    uint32_t min_ovh = 0xFFFFFFFFUL;
    const uint32_t warmup = 8U;
    const uint32_t samples = 64U;

    __disable_irq();
    for (uint32_t r = 0U; r < (warmup + samples); r++) {
        uint32_t idx_r = (r < warmup) ? r : (r - warmup);
        uint32_t base  = (idx_r * 20U) & (COORD_BUF_LEN - 1U);

        __DSB();
        __ISB();
        uint32_t t0 = DWT->CYCCNT;
        g_sink = run_hyperperiod_dummy(base);
        __DSB();
        __ISB();
        uint32_t t1 = DWT->CYCCNT;

        if (r < warmup) {
            continue;
        }

        uint32_t raw = t1 - t0;
        if (raw < min_ovh) {
            min_ovh = raw;
        }
    }
    __enable_irq();

    return min_ovh;
}

static void benchmark_hyperperiod(uint32_t hclk_mhz,
                                  uint32_t *out_net_avg_x100,
                                  uint32_t *out_net_jit,
                                  uint32_t *out_net_wcet)
{
    uint32_t ovh_hp = measure_hyperperiod_overhead();

    uint32_t raw_min = 0xFFFFFFFFUL, raw_max = 0U;
    uint64_t raw_sum = 0ULL;
    uint32_t net_min = 0xFFFFFFFFUL, net_max = 0U;
    uint64_t net_sum = 0ULL;

    __disable_irq();
    for (uint32_t r = 0U; r < (N_WARMUP_HYPER + N_HYPER_RUNS); r++) {
        uint32_t idx_r = (r < N_WARMUP_HYPER) ? r : (r - N_WARMUP_HYPER);
        uint32_t base  = (idx_r * 23U) & (COORD_BUF_LEN - 1U);

        __DSB();
        __ISB();
        uint32_t t0 = DWT->CYCCNT;
        g_sink = run_hyperperiod_once(base);
        __DSB();
        __ISB();
        uint32_t t1 = DWT->CYCCNT;

        if (r < N_WARMUP_HYPER) {
            continue;
        }

        uint32_t raw = t1 - t0;
        uint32_t net = (raw > ovh_hp) ? (raw - ovh_hp) : 0U;

        if (raw < raw_min) raw_min = raw;
        if (raw > raw_max) raw_max = raw;
        raw_sum += raw;

        if (net < net_min) net_min = net;
        if (net > net_max) net_max = net;
        net_sum += net;
    }
    __enable_irq();

    uint32_t cold_raw_wcet = 0U;
    uint32_t cold_net_wcet = 0U;

    __disable_irq();
    for (uint32_t r = 0U; r < (N_WARMUP_COLD + N_HYPER_RUNS); r++) {
        uint32_t idx_r = (r < N_WARMUP_COLD) ? 0U : (r - N_WARMUP_COLD);
        uint32_t base  = (idx_r * 29U) & (COORD_BUF_LEN - 1U);

        flash_flush_dcache();

        __DSB();
        __ISB();
        uint32_t t0 = DWT->CYCCNT;
        g_sink = run_hyperperiod_once(base);
        __DSB();
        __ISB();
        uint32_t t1 = DWT->CYCCNT;

        if (r < N_WARMUP_COLD) {
            continue;
        }

        uint32_t raw = t1 - t0;
        uint32_t net = (raw > ovh_hp) ? (raw - ovh_hp) : 0U;

        if (raw > cold_raw_wcet) cold_raw_wcet = raw;
        if (net > cold_net_wcet) cold_net_wcet = net;
    }
    __enable_irq();

    uint32_t net_avg_x100 = (uint32_t)((net_sum * 100ULL) / N_HYPER_RUNS);
    uint32_t raw_avg_x100 = (uint32_t)((raw_sum * 100ULL) / N_HYPER_RUNS);
    uint32_t net_jit      = net_max - net_min;
    uint32_t raw_jit      = raw_max - raw_min;
    uint32_t wcet_us_x100 = (uint32_t)(((uint64_t)cold_net_wcet * 100ULL) / hclk_mhz);

    *out_net_avg_x100 = net_avg_x100;
    *out_net_jit      = net_jit;
    *out_net_wcet     = cold_net_wcet;

    uart_printf("\r\n--- [Hyperperiod (1 ms, 20 ticks, 88 interleaved calls, Pass2-SPM-16K 0/8/2, N=%u)] ---\r\n",
                (unsigned)N_HYPER_RUNS);
    uart_printf("  Harness Dummy Overhead = %lu cyc\r\n", (unsigned long)ovh_hp);
    uart_printf("  [NET | Overhead Subtracted] avg=%lu.%02lu cyc | min=%lu, max=%lu, jit=%lu cyc | Cold_DC oWCET=%lu cyc (%lu.%02lu us)\r\n",
                (unsigned long)(net_avg_x100 / 100U), (unsigned long)(net_avg_x100 % 100U),
                (unsigned long)net_min, (unsigned long)net_max, (unsigned long)net_jit,
                (unsigned long)cold_net_wcet,
                (unsigned long)(wcet_us_x100 / 100U), (unsigned long)(wcet_us_x100 % 100U));
    uart_printf("  [RAW | Including Harness  ] avg=%lu.%02lu cyc | min=%lu, max=%lu, jit=%lu cyc | Cold_DC oWCET=%lu cyc\r\n",
                (unsigned long)(raw_avg_x100 / 100U), (unsigned long)(raw_avg_x100 % 100U),
                (unsigned long)raw_min, (unsigned long)raw_max, (unsigned long)raw_jit,
                (unsigned long)cold_raw_wcet);
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_LPUART1_UART_Init();

  /* USER CODE BEGIN 2 */
  dwt_init();
  init_test_coords();
  flash_art_enable_all();

  /* 8종 Pass 2 SPM 상주 대상만 CCM SRAM(0x10000000, 0-WS)으로 초기화 (fw_limit & diagnosis는 Flash) */
  init_fluxD_spm();
  init_fluxQ_spm();
  init_cogging_trq_spm();
  init_pwm_comp_spm();
  init_inv_loss_spm();
  LUT6_INIT_SPM();
  init_eff_map_spm();
  LUT8_INIT_SPM();
  __DSB();
  __ISB();

  const TableBenchDesc k_tables[NUM_LUTS] = {
      { "fluxD",       20U, "dya(SPM)",   true,  0U, (uintptr_t)&k_flash_fluxD_ctx,       (uintptr_t)&g_spm_fluxD_ctx,       (uint32_t)sizeof(k_flash_fluxD_ctx) },
      { "fluxQ",       20U, "dya(SPM)",   true,  1U, (uintptr_t)&k_flash_fluxQ_ctx,       (uintptr_t)&g_spm_fluxQ_ctx,       (uint32_t)sizeof(k_flash_fluxQ_ctx) },
      { "cogging_trq", 20U, "dya(SPM)",   true,  2U, (uintptr_t)&k_flash_cogging_trq_ctx, (uintptr_t)&g_spm_cogging_trq_ctx, (uint32_t)sizeof(k_flash_cogging_trq_ctx) },
      { "pwm_comp",    20U, "dya(SPM)",   true,  3U, (uintptr_t)&k_flash_pwm_comp_ctx,    (uintptr_t)&g_spm_pwm_comp_ctx,    (uint32_t)sizeof(k_flash_pwm_comp_ctx) },
      { "fw_limit",     2U, "dya(Flash)", false, 4U, (uintptr_t)&k_flash_fw_limit_ctx,    0UL,                               (uint32_t)sizeof(k_flash_fw_limit_ctx) },
      { "inv_loss",     2U, "dya(SPM)",   true,  5U, (uintptr_t)&k_flash_inv_loss_ctx,    (uintptr_t)&g_spm_inv_loss_ctx,    (uint32_t)sizeof(k_flash_inv_loss_ctx) },
      { LUT6_NAME,      1U, "dya(SPM)",   true,  6U, (uintptr_t)&LUT6_FLASH_CTX,          (uintptr_t)&LUT6_SPM_CTX,          (uint32_t)sizeof(LUT6_FLASH_CTX) },
      { "eff_map",      1U, "dya(SPM)",   true,  7U, (uintptr_t)&k_flash_eff_map_ctx,     (uintptr_t)&g_spm_eff_map_ctx,     (uint32_t)sizeof(k_flash_eff_map_ctx) },
      { LUT8_NAME,      1U, "dya(SPM)",   true,  8U, (uintptr_t)&LUT8_FLASH_CTX,          (uintptr_t)&LUT8_SPM_CTX,          (uint32_t)sizeof(LUT8_FLASH_CTX) },
      { LUT9_NAME,      1U, "raw(Flash)", false, 9U, (uintptr_t)&LUT9_FLASH_CTX,          0UL,                               (uint32_t)sizeof(LUT9_FLASH_CTX) }
  };

  uint32_t hclk_hz  = HAL_RCC_GetHCLKFreq();
  uint32_t hclk_mhz = hclk_hz / 1000000UL;

  uart_printf("\r\n==================================================================================\r\n");
  uart_printf(" STM32G474RE 10-LUT (129x129) Pass2-SPM-16K (0/8/2) Benchmark\r\n");
  uart_printf("==================================================================================\r\n");
  uart_printf("HCLK = %lu Hz | Per-LUT Exact Physical Domains Enabled\r\n", (unsigned long)hclk_hz);

  uint32_t total_rom_raw = 0U, total_rom_a32 = 0U;
  uint32_t total_spm_raw = 0U, total_spm_a32 = 0U;

  for (uint32_t i = 0U; i < NUM_LUTS; i++) {
      const TableBenchDesc *t = &k_tables[i];
      uint32_t a32 = ALIGN32_UP(t->ctx_bytes);
      bool ok_flash = (t->flash_addr >= 0x08000000UL) && ((t->flash_addr + t->ctx_bytes) <= 0x08080000UL);
      bool ok_spm   = (!t->in_spm) ||
                      ((t->spm_addr >= 0x10000000UL) && ((t->spm_addr + t->ctx_bytes) <= 0x10008000UL));

      total_rom_raw += t->ctx_bytes;
      total_rom_a32 += a32;
      if (t->in_spm) {
          total_spm_raw += t->ctx_bytes;
          total_spm_a32 += a32;
      }

      uart_printf("  %-11s | %-11s | Flash=0x%08lX(%d) | SPM=0x%08lX(%d) | sizeof=%5lu B (a32=%5lu B)\r\n",
                  t->name, t->mode_str,
                  (unsigned long)t->flash_addr, ok_flash ? 1 : 0,
                  (unsigned long)t->spm_addr,   ok_spm ? 1 : 0,
                  (unsigned long)t->ctx_bytes,  (unsigned long)a32);
  }

  uint32_t rom_kib_x10 = (uint32_t)(((uint64_t)total_rom_a32 * 10ULL + 512ULL) / 1024ULL);
  uint32_t spm_kib_x10 = (uint32_t)(((uint64_t)total_spm_a32 * 10ULL + 512ULL) / 1024ULL);
  uart_printf("  TOTAL RODATA: sizeof=%lu B | aligned32=%lu B (%lu.%lu KiB, budget=128.0 KiB -> %s; add .text)\r\n",
              (unsigned long)total_rom_raw, (unsigned long)total_rom_a32,
              (unsigned long)(rom_kib_x10 / 10U), (unsigned long)(rom_kib_x10 % 10U),
              (total_rom_a32 > ROM_BUDGET_BYTES) ? "EXCEEDS" : "OK");
  uart_printf("  TOTAL SPM   : sizeof=%lu B | aligned32=%lu B (%lu.%lu KiB, budget=16.0 KiB -> %s)\r\n",
              (unsigned long)total_spm_raw, (unsigned long)total_spm_a32,
              (unsigned long)(spm_kib_x10 / 10U), (unsigned long)(spm_kib_x10 % 10U),
              (total_spm_a32 > SPM_BUDGET_BYTES) ? "EXCEEDS" : "OK");

  uint32_t ovh_single = measure_single_call_overhead();
  uart_printf("\r\nSingle-Call Overhead (ART ON: PRFT=1, IC=1, DC=1) = %lu cyc\r\n",
              (unsigned long)ovh_single);

  uart_printf("\r\n--- [Per-LUT Measurements (Pass2-SPM-16K 0/8/2)] ---\r\n");
  for (uint32_t i = 0U; i < NUM_LUTS; i++) {
      benchmark_single_lut(&k_tables[i], ovh_single, hclk_mhz, &g_results[i]);
  }

  uint32_t hp_avg_x100 = 0U, hp_jit = 0U, hp_wcet = 0U;
  benchmark_hyperperiod(hclk_mhz, &hp_avg_x100, &hp_jit, &hp_wcet);

  uart_printf("\r\n==================================================================================\r\n");
  uart_printf(" Pass2-SPM-16K (0/8/2) Summary\r\n");
  uart_printf("==================================================================================\r\n");
  uart_printf("  RODATA/SPM = %lu.%lu / %lu.%lu KiB | Avg = %lu.%02lu | Jit = %lu | oWCET = %lu | 0/8/2\r\n",
              (unsigned long)(rom_kib_x10 / 10U), (unsigned long)(rom_kib_x10 % 10U),
              (unsigned long)(spm_kib_x10 / 10U), (unsigned long)(spm_kib_x10 % 10U),
              (unsigned long)(hp_avg_x100 / 100U), (unsigned long)(hp_avg_x100 % 100U),
              (unsigned long)hp_jit, (unsigned long)hp_wcet);
  uart_printf("==================================================================================\r\n");
  uart_printf("=== Benchmark Done ===\r\n");
  /* USER CODE END 2 */

  while (1)
  {
  }
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV6;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) Error_Handler();

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK) Error_Handler();
}

static void MX_LPUART1_UART_Init(void)
{
  hlpuart1.Instance = LPUART1;
  hlpuart1.Init.BaudRate = 115200;
  hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
  hlpuart1.Init.StopBits = UART_STOPBITS_1;
  hlpuart1.Init.Parity = UART_PARITY_NONE;
  hlpuart1.Init.Mode = UART_MODE_TX_RX;
  hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  hlpuart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&hlpuart1) != HAL_OK) Error_Handler();
  if (HAL_UARTEx_SetTxFifoThreshold(&hlpuart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK) Error_Handler();
  if (HAL_UARTEx_SetRxFifoThreshold(&hlpuart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK) Error_Handler();
  if (HAL_UARTEx_DisableFifoMode(&hlpuart1) != HAL_OK) Error_Handler();
}

static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
}

void Error_Handler(void)
{
  __disable_irq();
  while (1) {}
}
#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint8_t *line) {}
#endif
