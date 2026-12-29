/* SPDX-License-Identifier: Apache-2.0 */
/* fisica_pro.c v3: 6-in-1 Visual Physics Lab (.f3x) with custom LVGL 40x40 icons
 * for Samsung Galaxy Fit3 (SM-R390, R390XXU0AZA3).
 *
 * Menu 1/2:
 *   1. Empuxo     - Archimedes tank + floating/sinking cube + exact acting E
 *   2. Dilatacao  - Thermal expansion bar + ruler ticks + heat gauge
 *   3. Refracao   - Snell's Law ray tracer + Total Internal Reflection
 *
 * Menu 2/2:
 *   4. Orbitas    - Animated Kepler satellite orbiting Earth (ISS..GEO)
 *   5. Lorentz    - Special Relativity visual length contraction & time dilation
 *   6. Decibeis   - Live sound wave equalizer & inverse-square distance attenuation
 */
#include "ui.h"
#include "fisica_pro_assets.h"

#define C_PANEL   0x1903
#define C_SPACE   0x0842
#define C_RIM_BLU 0x34bf
#define C_RIM_ORG 0xf4e8
#define C_RIM_PUR 0xa33f
#define C_RIM_GRN 0x2e69
#define C_CYAN    0x5e7f
#define C_PURPLE  0xb39f
#define C_WATER   0x1c7d
#define C_WATER_H 0x563f
#define C_SEA     0x1333
#define C_OIL     0xb442
#define C_MERC    0x8c71
#define C_GREEN   0x3666
#define C_ORANGE  0xfc08
#define C_RED     0xf2c8
#define C_GOLD    0xfee8

enum {
    PAGE_NONE  = 0xff,
    PAGE_MENU1 = 0,
    PAGE_MENU2 = 1,
    PAGE_EMP   = 2,
    PAGE_DIL   = 3,
    PAGE_SNL   = 4,
    PAGE_KEP   = 5,
    PAGE_LOR   = 6,
    PAGE_DB    = 7
};

typedef struct {
    u8 page, next_page, last_menu;

    /* 1. Empuxo */
    u8 emp_liq, emp_sel;
    i32 emp_v_l, emp_m_kg;
    lv_obj_t *emp_water, *emp_surf, *emp_block, *emp_badge;

    /* 2. Dilatacao */
    u8 dil_mat, dil_sel;
    i32 dil_l0, dil_dt;
    lv_obj_t *dil_bar, *dil_ext, *dil_heat;

    /* 3. Snell Refraction */
    u8 snl_m1, snl_m2, snl_ang_idx; /* media 0..3; angle 0..4 (15..75 deg) */
    lv_obj_t *snl_blk, *snl_in[5], *snl_out[5];

    /* 4. Kepler Orbits */
    u8 kep_idx; /* 0..5: ISS, Hubble, LEO, MEO, GPS, GEO */
    u32 kep_t0;
    lv_obj_t *kep_ring[12], *kep_sat;

    /* 5. Lorentz Relativity */
    u8 lor_idx; /* 0..7: 10..99% c */
    lv_obj_t *lor_ship;

    /* 6. Decibels */
    u8 db_step; /* 0..6 -> 1, 2, 4, 8, 16, 32, 64 m */
    i32 db_src; /* 40..130 dB */
    lv_obj_t *db_bars[9];

    lv_obj_t *view;
    lv_timer_t *timer;
    lv_obj_t *l1, *l2, *l3, *l4, *l5;
    char t1[TXT_MAX], t2[TXT_MAX], t3[TXT_MAX], t4[TXT_MAX], t5[TXT_MAX];
} FisPro;

/* ---- helpers ---- */
static char *fmt_fix(char *b, i32 v, u32 div, int frac, const char *suf) {
    if (v < 0) { *b++ = '-'; v = -v; }
    u32 uv = (u32)v;
    b = putn(b, uv / div, 1);
    *b++ = '.';
    b = putn(b, uv % div, frac);
    return put(b, suf);
}

static i32 smooth_sin_x1000(u32 ph) {
    ph %= 1000u;
    i32 sign = 1;
    if (ph >= 500u) { ph -= 500u; sign = -1; }
    i32 u = (i32)ph;
    return sign * ((4 * u * (500 - u)) / 250);
}
static i32 smooth_cos_x1000(u32 ph) { return smooth_sin_x1000(ph + 250u); }

static i32 isqrt_u32(u32 n) {
    if (n == 0) return 0;
    u32 x = n, y = (x + 1u) >> 1;
    while (y < x) { x = y; y = (x + n / x) >> 1; }
    return (i32)x;
}

/* Fast integer arcsin in degrees (0..90) for s in 0..1000 */
static u32 asin_deg(u32 s) {
    static const u16 tbl[10] = { 0, 174, 342, 500, 643, 766, 866, 940, 985, 1000 };
    if (s >= 1000u) return 90u;
    for (u32 i = 0; i < 9; i++) {
        if (s <= tbl[i + 1]) {
            u32 span = (u32)(tbl[i + 1] - tbl[i]);
            return i * 10u + (span ? ((s - tbl[i]) * 10u + span / 2u) / span : 0u);
        }
    }
    return 90u;
}

static lv_obj_t *mk_decor(lv_obj_t *parent, i32 x, i32 y, i32 w, i32 h, i32 r, u16 c) {
    lv_obj_t *o = mk_box(parent, x, y, w, h, r, c);
    lv_obj_clear_flag(o, FL_CLICKABLE);
    return o;
}

static void request_page(FisPro *s, u8 page) { s->next_page = page; }

/* ---- lookup tables via switch (position-independent, zero data relocations) ---- */
static const char *liq_name(u8 i) { switch (i) { case 0: return "Agua"; case 1: return "Mar"; case 2: return "Oleo"; default: return "Mercurio"; } }
static u32 liq_rho(u8 i)          { switch (i) { case 0: return 1000u; case 1: return 1025u; case 2: return 850u; default: return 13600u; } }
static u16 liq_col(u8 i)          { switch (i) { case 0: return C_WATER; case 1: return C_SEA; case 2: return C_OIL; default: return C_MERC; } }
static u16 liq_hi(u8 i)           { switch (i) { case 0: return C_WATER_H; case 1: return C_CYAN; case 2: return C_GOLD; default: return C_WHITE; } }

static const char *mat_name(u8 i) { switch (i) { case 0: return "Aco"; case 1: return "Aluminio"; case 2: return "Cobre"; default: return "Vidro"; } }
static u32 mat_alpha_e6(u8 i)     { switch (i) { case 0: return 12u; case 1: return 23u; case 2: return 17u; default: return 9u; } }
static u16 mat_col(u8 i)          { switch (i) { case 0: return C_MUTED; case 1: return C_CYAN; case 2: return C_ORANGE; default: return C_GREEN; } }

static const char *snl_name(u8 i) { switch (i) { case 0: return "Ar"; case 1: return "Agua"; case 2: return "Vidro"; default: return "Diam."; } }
static u32 snl_n_x100(u8 i)       { switch (i) { case 0: return 100u; case 1: return 133u; case 2: return 152u; default: return 242u; } }
static u16 snl_col(u8 i)          { switch (i) { case 0: return 0x10a3; case 1: return 0x1316; case 2: return 0x2359; default: return 0x3b9d; } }
static u32 snl_sin_x1000(u8 i)    { switch (i) { case 0: return 259u; case 1: return 500u; case 2: return 707u; case 3: return 866u; default: return 966u; } }
static u32 snl_cos_x1000(u8 i)    { switch (i) { case 0: return 966u; case 1: return 866u; case 2: return 707u; case 3: return 500u; default: return 259u; } }

static const char *kep_name(u8 i) { switch (i) { case 0: return "ISS (LEO)"; case 1: return "Hubble"; case 2: return "LEO Alta"; case 3: return "MEO"; case 4: return "GPS"; default: return "GEO"; } }
static u32 kep_alt_km(u8 i)       { switch (i) { case 0: return 400u; case 1: return 540u; case 2: return 2000u; case 3: return 10000u; case 4: return 20200u; default: return 35786u; } }
static u32 kep_vel_x100(u8 i)     { switch (i) { case 0: return 767u; case 1: return 759u; case 2: return 690u; case 3: return 493u; case 4: return 387u; default: return 307u; } }
static u32 kep_per_min(u8 i)      { switch (i) { case 0: return 93u; case 1: return 95u; case 2: return 127u; case 3: return 348u; case 4: return 718u; default: return 1436u; } }
static u32 kep_anim_ms(u8 i)      { switch (i) { case 0: return 1800u; case 1: return 2100u; case 2: return 2600u; case 3: return 3600u; case 4: return 4800u; default: return 6400u; } }

static u32 lor_beta_pct(u8 i)     { switch (i) { case 0: return 10u; case 1: return 30u; case 2: return 50u; case 3: return 70u; case 4: return 80u; case 5: return 90u; case 6: return 95u; default: return 99u; } }
static u32 lor_gamma_x100(u8 i)   { switch (i) { case 0: return 101u; case 1: return 105u; case 2: return 115u; case 3: return 140u; case 4: return 167u; case 5: return 229u; case 6: return 320u; default: return 709u; } }

/* ---- Lab 1: Empuxo ---- */
static void update_emp(FisPro *s) {
    char b[TXT_MAX], *p;
    if (s->emp_v_l < 1) s->emp_v_l = 1;
    if (s->emp_v_l > 100) s->emp_v_l = 100;
    if (s->emp_m_kg < 1) s->emp_m_kg = 1;
    if (s->emp_m_kg > 200) s->emp_m_kg = 200;

    u32 rho = liq_rho(s->emp_liq), v_l = (u32)s->emp_v_l, m = (u32)s->emp_m_kg;
    u32 emax_x10 = (rho * v_l * 981u) / 10000u;
    u32 peso_x10 = (m * 981u) / 10u;
    u32 denom = rho * v_l;
    u32 pct_sub = denom ? ((m * 100000u) / denom) : 100u;
    int floats = (peso_x10 <= emax_x10);
    if (pct_sub > 100u) pct_sub = 100u;
    u32 emp_real_x10 = floats ? peso_x10 : emax_x10;

    set_txt(s->l5, s->t5, liq_name(s->emp_liq));
    set_bg_color(s->emp_water, liq_col(s->emp_liq));
    set_bg_color(s->emp_surf, liq_hi(s->emp_liq));

    i32 blk_h = 34;
    i32 blk_y = floats ? (36 - (blk_h - (i32)((pct_sub * (u32)blk_h) / 100u))) : (104 - blk_h);
    if (blk_y < 4) blk_y = 4;
    lv_obj_set_pos(s->emp_block, 96, blk_y);
    set_bg_color(s->emp_block, floats ? C_GOLD : C_RED);
    set_bg_color(s->emp_badge, floats ? 0x1324 : 0x4082);

    p = put(b, s->emp_sel == 0 ? ">V:" : " V:"); p = putn(p, v_l, 1); p = put(p, "L ");
    p = put(p, s->emp_sel == 1 ? ">m:" : " m:"); p = putn(p, m, 1); put(p, "kg");
    set_txt(s->l1, s->t1, b);

    p = put(b, "E: ");
    if (emp_real_x10 < 100000u) fmt_fix(p, (i32)emp_real_x10, 10, 1, " N");
    else { p = putn(p, emp_real_x10 / 10u, 1); put(p, " N"); }
    set_txt(s->l2, s->t2, b);

    p = put(b, "P: "); fmt_fix(p, (i32)peso_x10, 10, 1, " N");
    set_txt(s->l3, s->t3, b);

    if (floats) {
        p = put(b, "Flutua "); p = putn(p, pct_sub, 1); put(p, "%");
        set_txt(s->l4, s->t4, b); set_text_color(s->l4, C_GREEN);
    } else {
        set_txt(s->l4, s->t4, "Afunda! 100%"); set_text_color(s->l4, C_RED);
    }
}

/* ---- Lab 2: Dilatacao ---- */
static void update_dil(FisPro *s) {
    char b[TXT_MAX], *p;
    if (s->dil_l0 < 1) s->dil_l0 = 1;
    if (s->dil_l0 > 100) s->dil_l0 = 100;
    if (s->dil_dt < 5) s->dil_dt = 5;
    if (s->dil_dt > 500) s->dil_dt = 500;

    u32 alpha = mat_alpha_e6(s->dil_mat), l0 = (u32)s->dil_l0, dt = (u32)s->dil_dt;
    u32 dl_mm_x100 = (l0 * alpha * dt) / 10u;

    set_txt(s->l5, s->t5, mat_name(s->dil_mat));
    set_bg_color(s->dil_bar, mat_col(s->dil_mat));

    i32 ext_w = (i32)(dl_mm_x100 / 200u);
    if (ext_w < 4 && dl_mm_x100 > 0) ext_w = 4;
    if (ext_w > 64) ext_w = 64;
    lv_obj_set_size(s->dil_ext, ext_w, 30);

    i32 hw = (i32)((dt * 212u) / 500u);
    if (hw < 8) hw = 8;
    lv_obj_set_size(s->dil_heat, hw, 6);
    set_bg_color(s->dil_heat, (dt < 120) ? C_CYAN : (dt < 260 ? C_GOLD : C_RED));

    p = put(b, s->dil_sel == 0 ? ">L0:" : " L0:"); p = putn(p, l0, 1); put(p, " m"); set_txt(s->l1, s->t1, b);
    p = put(b, s->dil_sel == 1 ? ">dT:" : " dT:"); p = putn(p, dt, 1); put(p, " C"); set_txt(s->l2, s->t2, b);
    p = put(b, "dL: "); fmt_fix(p, (i32)dl_mm_x100, 100, 2, " mm"); set_txt(s->l3, s->t3, b);
    p = put(b, "a="); p = putn(p, alpha, 1); put(p, "e-6 /C"); set_txt(s->l4, s->t4, b);
}

/* ---- Lab 3: Snell Refraction ---- */
static void update_snl(FisPro *s) {
    char b[TXT_MAX], *p;
    u32 n1 = snl_n_x100(s->snl_m1), n2 = snl_n_x100(s->snl_m2);
    u32 th1 = (u32)(s->snl_ang_idx + 1) * 15u;
    u32 s1 = snl_sin_x1000(s->snl_ang_idx), c1 = snl_cos_x1000(s->snl_ang_idx);
    u32 s2 = (n1 * s1) / n2;
    int tir = (s2 >= 1000u);

    set_bg_color(s->snl_blk, snl_col(s->snl_m2));

    /* Center interface point inside 244x108 arena is (122, 54); ray radius 46 px */
    i32 cx = 122, cy = 54, rad = 46;
    i32 in_dx = -(i32)((rad * s1) / 1000u);
    i32 in_dy = -(i32)((rad * c1) / 1000u);
    for (int k = 0; k < 5; k++) {
        i32 x = cx + (in_dx * (5 - k)) / 5 - 3;
        i32 y = cy + (in_dy * (5 - k)) / 5 - 3;
        lv_obj_set_pos(s->snl_in[k], x, y);
    }

    i32 out_dx, out_dy;
    u16 out_col;
    if (tir) {
        /* Reflects symmetrically back into top medium! */
        out_dx = (i32)((rad * s1) / 1000u);
        out_dy = -(i32)((rad * c1) / 1000u);
        out_col = C_RED;
    } else {
        u32 c2 = (u32)isqrt_u32(1000000u - s2 * s2);
        out_dx = (i32)((rad * s2) / 1000u);
        out_dy = (i32)((rad * c2) / 1000u);
        out_col = C_CYAN;
    }
    for (int k = 0; k < 5; k++) {
        i32 x = cx + (out_dx * (k + 1)) / 5 - 3;
        i32 y = cy + (out_dy * (k + 1)) / 5 - 3;
        lv_obj_set_pos(s->snl_out[k], x, y);
        set_bg_color(s->snl_out[k], out_col);
    }

    p = put(b, snl_name(s->snl_m1)); p = put(p, " -> "); put(p, snl_name(s->snl_m2));
    set_txt(s->l1, s->t1, b);

    p = put(b, "n1:"); fmt_fix(p, (i32)n1, 100, 2, " ");
    p = b; while (*p) p++;
    p = put(p, "n2:"); fmt_fix(p, (i32)n2, 100, 2, "");
    set_txt(s->l2, s->t2, b);

    p = put(b, "Inc: "); p = putn(p, th1, 1); put(p, " deg");
    set_txt(s->l3, s->t3, b);

    if (tir) {
        set_txt(s->l4, s->t4, "Reflexao Total!");
        set_text_color(s->l4, C_RED);
    } else {
        u32 th2 = asin_deg(s2);
        p = put(b, "Ref: "); p = putn(p, th2, 1); put(p, " deg");
        set_txt(s->l4, s->t4, b);
        set_text_color(s->l4, C_CYAN);
    }
}

/* ---- Lab 4: Kepler Orbits ---- */
static void update_kep(FisPro *s) {
    char b[TXT_MAX], *p;
    u8 idx = s->kep_idx;
    set_txt(s->l5, s->t5, kep_name(idx));

    i32 r_px = 24 + (i32)idx * 5; /* 24..49 px inside 244x112 arena, center (122, 56) */
    for (int k = 0; k < 12; k++) {
        u32 ph = (u32)k * 1000u / 12u;
        i32 x = 122 + (r_px * smooth_cos_x1000(ph)) / 1000 - 2;
        i32 y = 56  + (r_px * smooth_sin_x1000(ph)) / 1000 - 2;
        lv_obj_set_pos(s->kep_ring[k], x, y);
    }

    p = put(b, "Alt: "); p = putn(p, kep_alt_km(idx), 1); put(p, " km");
    set_txt(s->l1, s->t1, b);

    p = put(b, "v: "); fmt_fix(p, (i32)kep_vel_x100(idx), 100, 2, " km/s");
    set_txt(s->l2, s->t2, b);

    u32 mins = kep_per_min(idx);
    if (mins < 200u) {
        p = put(b, "T: "); p = putn(p, mins, 1); put(p, " min");
    } else {
        p = put(b, "T: "); fmt_fix(p, (i32)((mins * 10u) / 60u), 10, 1, " h");
    }
    set_txt(s->l3, s->t3, b);
}

static void animate_kep(FisPro *s) {
    if (!s->kep_sat) return;
    u32 per = kep_anim_ms(s->kep_idx);
    u32 ph = (((lv_tick_get() - s->kep_t0) % per) * 1000u) / per;
    i32 r_px = 24 + (i32)s->kep_idx * 5;
    i32 sx = 122 + (r_px * smooth_cos_x1000(ph)) / 1000 - 5;
    i32 sy = 56  + (r_px * smooth_sin_x1000(ph)) / 1000 - 5;
    lv_obj_set_pos(s->kep_sat, sx, sy);
}

/* ---- Lab 5: Lorentz Relativity ---- */
static void update_lor(FisPro *s) {
    char b[TXT_MAX], *p;
    u32 beta = lor_beta_pct(s->lor_idx);
    u32 gam  = lor_gamma_x100(s->lor_idx);
    u32 len_pct = 10000u / gam; /* 14..99 % */

    i32 w_px = (i32)((180u * len_pct) / 100u);
    if (w_px < 16) w_px = 16;
    lv_obj_set_size(s->lor_ship, w_px, 22);
    lv_obj_set_pos(s->lor_ship, 32 + (180 - w_px) / 2, 54);
    set_bg_color(s->lor_ship, (beta < 60) ? C_CYAN : (beta < 92 ? C_PURPLE : C_RED));

    p = put(b, "v = "); p = putn(p, beta, 1); put(p, "% de c");
    set_txt(s->l1, s->t1, b);

    p = put(b, "y = "); fmt_fix(p, (i32)gam, 100, 2, "x");
    set_txt(s->l2, s->t2, b);

    p = put(b, "Comp: "); p = putn(p, len_pct, 1); put(p, "% L0");
    set_txt(s->l3, s->t3, b);

    p = put(b, "1h = "); fmt_fix(p, (i32)gam, 100, 2, "h Terra");
    set_txt(s->l4, s->t4, b);
}

/* ---- Lab 6: Decibels & Sound Waves ---- */
static void update_db(FisPro *s) {
    char b[TXT_MAX], *p;
    if (s->db_src < 40) s->db_src = 40;
    if (s->db_src > 130) s->db_src = 130;
    if (s->db_step > 6) s->db_step = 6;

    u32 dist_m = 1u << s->db_step; /* 1..64 m */
    i32 cur_db = s->db_src - (i32)s->db_step * 6;
    if (cur_db < 0) cur_db = 0;

    p = put(b, "Fonte: "); p = putn(p, (u32)s->db_src, 1); p = put(p, "dB @ ");
    p = putn(p, dist_m, 1); put(p, "m");
    set_txt(s->l1, s->t1, b);

    p = putn(b, (u32)cur_db, 1); put(p, " dB");
    set_txt(s->l2, s->t2, b);
    u16 col = (cur_db < 70) ? C_GREEN : (cur_db < 85 ? C_GOLD : C_RED);
    set_text_color(s->l2, col);

    const char *ref =
        (cur_db < 35) ? "Silencio / Quarto" :
        (cur_db < 55) ? "Biblioteca" :
        (cur_db < 70) ? "Conversa normal" :
        (cur_db < 85) ? "Transito intenso" :
        (cur_db < 105) ? "Alerta! (>=85dB)" : "Show / Risco!";
    set_txt(s->l3, s->t3, ref);
}

static void animate_db(FisPro *s) {
    i32 cur_db = s->db_src - (i32)s->db_step * 6;
    if (cur_db < 0) cur_db = 0;
    u16 col = (cur_db < 70) ? C_GREEN : (cur_db < 85 ? C_GOLD : C_RED);
    u32 t = lv_tick_get();
    for (int k = 0; k < 9; k++) {
        if (!s->db_bars[k]) continue;
        u32 ph = ((t + (u32)k * 130u) % 900u) * 1000u / 900u;
        i32 wave = (smooth_sin_x1000(ph) + 1000) / 2; /* 0..1000 */
        i32 base_h = (cur_db * 66) / 130;             /* 0..66 px */
        i32 h = 8 + (base_h * (650 + (wave * 350) / 1000)) / 1000;
        if (h > 76) h = 76;
        lv_obj_set_size(s->db_bars[k], 16, h);
        lv_obj_set_pos(s->db_bars[k], 18 + k * 24, 86 - h);
        set_bg_color(s->db_bars[k], col);
    }
}

/* ---- event callbacks ---- */
#define NAV_CB(fn, pg) static void fn(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { motor_once(1, 1); request_page((FisPro *)lv_event_get_user_data(e), pg); } }
NAV_CB(go_m1,  PAGE_MENU1)
NAV_CB(go_m2,  PAGE_MENU2)
NAV_CB(go_emp, PAGE_EMP)
NAV_CB(go_dil, PAGE_DIL)
NAV_CB(go_snl, PAGE_SNL)
NAV_CB(go_kep, PAGE_KEP)
NAV_CB(go_lor, PAGE_LOR)
NAV_CB(go_db,  PAGE_DB)

static void emp_liq_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->emp_liq = (u8)((s->emp_liq + 1) % 4); motor_once(1, 1); update_emp(s); } }
static void emp_sel_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->emp_sel ^= 1; motor_once(1, 1); update_emp(s); } }
static void emp_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); if (!s->emp_sel) s->emp_v_l -= 5; else s->emp_m_kg -= 5; motor_once(1, 1); update_emp(s); } }
static void emp_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); if (!s->emp_sel) s->emp_v_l += 5; else s->emp_m_kg += 5; motor_once(1, 1); update_emp(s); } }

static void dil_mat_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->dil_mat = (u8)((s->dil_mat + 1) % 4); motor_once(1, 1); update_dil(s); } }
static void dil_sel_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->dil_sel ^= 1; motor_once(1, 1); update_dil(s); } }
static void dil_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); if (!s->dil_sel) s->dil_l0 -= 5; else s->dil_dt -= 20; motor_once(1, 1); update_dil(s); } }
static void dil_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); if (!s->dil_sel) s->dil_l0 += 5; else s->dil_dt += 20; motor_once(1, 1); update_dil(s); } }

static void snl_m1_cb(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->snl_m1 = (u8)((s->snl_m1 + 1) % 4); motor_once(1, 1); update_snl(s); } }
static void snl_m2_cb(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->snl_m2 = (u8)((s->snl_m2 + 1) % 4); motor_once(1, 1); update_snl(s); } }
static void snl_ang_cb(lv_event_t *e){ if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->snl_ang_idx = (u8)((s->snl_ang_idx + 1) % 5); motor_once(1, 1); update_snl(s); } }

static void kep_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); if (s->kep_idx > 0) s->kep_idx--; motor_once(1, 1); update_kep(s); } }
static void kep_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); if (s->kep_idx < 5) s->kep_idx++; motor_once(1, 1); update_kep(s); } }

static void lor_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); if (s->lor_idx > 0) s->lor_idx--; motor_once(1, 1); update_lor(s); } }
static void lor_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); if (s->lor_idx < 7) s->lor_idx++; motor_once(1, 1); update_lor(s); } }

static void db_src_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->db_src -= 10; motor_once(1, 1); update_db(s); } }
static void db_src_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->db_src += 10; motor_once(1, 1); update_db(s); } }
static void db_dist_cb(lv_event_t *e){ if (lv_event_get_code(e) == EV_CLICKED) { FisPro *s = (FisPro *)lv_event_get_user_data(e); s->db_step = (u8)((s->db_step + 1) % 7); motor_once(1, 1); update_db(s); } }

static void mk_icon_card(lv_obj_t *parent, i32 y, u16 rim, const Icon *ico, const char *title, const char *sub, u16 sub_col, void (*cb)(lv_event_t *), FisPro *s) {
    lv_obj_t *b = mk_box(parent, 8, y, 240, 92, 22, C_CARD);
    mk_decor(b, 0, 0, 240, 5, 2, rim);
    lv_obj_t *im = lv_img_create(b);
    lv_img_set_src(im, ico);
    lv_obj_set_pos(im, 14, 26);
    mk_text(b, 64, 18, 168, FT_BTN, C_WHITE, ALIGN_LEFT, title);
    mk_text(b, 64, 52, 168, FT_SMALL, sub_col, ALIGN_LEFT, sub);
    lv_obj_add_event_cb(b, cb, 0, s);
}

static void build_page(FisPro *s, u8 page) {
    s->page = page;
    s->next_page = PAGE_NONE;
    if (page == PAGE_MENU1 || page == PAGE_MENU2) s->last_menu = page;
    s->t1[0] = s->t2[0] = s->t3[0] = s->t4[0] = s->t5[0] = 0;
    s->l1 = s->l2 = s->l3 = s->l4 = s->l5 = 0;
    s->emp_water = s->emp_surf = s->emp_block = s->emp_badge = 0;
    s->dil_bar = s->dil_ext = s->dil_heat = 0;
    s->snl_blk = 0; for (int i = 0; i < 5; i++) { s->snl_in[i] = 0; s->snl_out[i] = 0; }
    s->kep_sat = 0; for (int i = 0; i < 12; i++) s->kep_ring[i] = 0;
    s->lor_ship = 0;
    for (int i = 0; i < 9; i++) s->db_bars[i] = 0;
    lv_obj_clean(s->view);

    if (page == PAGE_MENU1) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "FisicaPro 1/2");
        mk_icon_card(s->view,  38, C_RIM_BLU, &ICO_EMP, "Empuxo",    "Arquimedes", C_CYAN,   go_emp, s);
        mk_icon_card(s->view, 138, C_RIM_ORG, &ICO_DIL, "Dilatacao", "Termica",    C_ORANGE, go_dil, s);
        mk_icon_card(s->view, 238, C_RIM_PUR, &ICO_SNL, "Refracao",  "Lei Snell",  C_PURPLE, go_snl, s);
        mk_pill(s->view, 8, 340, 240, "Mais Labs >>", 0, go_m2, s);
        return;
    }

    if (page == PAGE_MENU2) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "FisicaPro 2/2");
        mk_icon_card(s->view,  38, C_RIM_GRN, &ICO_KEP, "Orbitas",  "Kepler/ISS", C_GREEN,  go_kep, s);
        mk_icon_card(s->view, 138, C_RIM_PUR, &ICO_LOR, "Lorentz",  "Relativid.", C_PURPLE, go_lor, s);
        mk_icon_card(s->view, 238, C_RIM_GRN, &ICO_DB,  "Decibeis", "Ondas Som",  C_GOLD,   go_db,  s);
        mk_pill(s->view, 8, 340, 240, "<< Voltar", 0, go_m1, s);
        return;
    }

    if (page == PAGE_EMP) {
        s->l5 = mk_text(s->view, 0, 4, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "");
        lv_obj_t *tank = mk_decor(s->view, 6, 32, 244, 110, 20, C_PANEL);
        s->emp_water = mk_decor(tank, 0, 36, 244, 74, 14, C_WATER);
        s->emp_surf  = mk_decor(tank, 8, 35, 228, 4, 2, C_WATER_H);
        s->emp_block = mk_decor(tank, 96, 20, 52, 34, 9, C_GOLD);
        mk_decor(s->emp_block, 6, 5, 22, 6, 3, C_WHITE);

        lv_obj_t *c = mk_decor(s->view, 6, 150, 244, 124, 20, C_CARD);
        s->l1 = mk_text(c, 0,  6, 244, FT_SMALL, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 32, 244, FT_SMALL, C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 58, 244, FT_SMALL, C_MUTED, ALIGN_CENTER, "");
        s->emp_badge = mk_decor(c, 16, 86, 212, 30, 15, 0x1324);
        s->l4 = mk_text(s->emp_badge, 0, 3, 212, FT_SMALL, C_GREEN, ALIGN_CENTER, "");

        mk_pill(s->view,   6, 282, 118, "-5", 0, emp_m, s);
        mk_pill(s->view, 132, 282, 118, "+5", 0, emp_p, s);
        mk_pill(s->view,   6, 340, 118, "V / m", 0, emp_sel_next, s);
        mk_pill(s->view, 132, 340, 118, "Liquido", 0, emp_liq_next, s);
        update_emp(s);
        return;
    }

    if (page == PAGE_DIL) {
        s->l5 = mk_text(s->view, 0, 4, 256, FT_SMALL, C_ORANGE, ALIGN_CENTER, "");
        lv_obj_t *arena = mk_decor(s->view, 6, 32, 244, 88, 20, C_PANEL);
        s->dil_bar = mk_decor(arena, 16, 18, 146, 30, 6, C_MUTED);
        s->dil_ext = mk_decor(arena, 162, 18, 8, 30, 4, C_RED);
        for (i32 x = 16; x <= 220; x += 26) mk_decor(arena, x, 53, 2, 8, 1, C_LINE);
        lv_obj_t *hbg = mk_decor(arena, 16, 68, 212, 6, 3, C_LINE);
        s->dil_heat = mk_decor(hbg, 0, 0, 40, 6, 3, C_CYAN);

        lv_obj_t *c = mk_decor(s->view, 6, 128, 244, 144, 20, C_CARD);
        s->l1 = mk_text(c, 0,   8, 244, FT_BTN,   C_WHITE,  ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0,  40, 244, FT_BTN,   C_CYAN,   ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0,  78, 244, FT_GAMES, C_ORANGE, ALIGN_CENTER, "");
        s->l4 = mk_text(c, 0, 116, 244, FT_SMALL, C_MUTED,  ALIGN_CENTER, "");

        mk_pill(s->view,   6, 282, 118, "-", 0, dil_m, s);
        mk_pill(s->view, 132, 282, 118, "+", 0, dil_p, s);
        mk_pill(s->view,   6, 340, 118, "L0 / dT", 0, dil_sel_next, s);
        mk_pill(s->view, 132, 340, 118, "Material", 0, dil_mat_next, s);
        update_dil(s);
        return;
    }

    if (page == PAGE_SNL) {
        mk_text(s->view, 0, 4, 256, FT_SMALL, C_PURPLE, ALIGN_CENTER, "Lei de Snell");
        lv_obj_t *arena = mk_decor(s->view, 6, 32, 244, 108, 20, C_SPACE);
        s->snl_blk = mk_decor(arena, 0, 54, 244, 54, 14, 0x1316);
        mk_decor(arena, 8, 53, 228, 2, 0, C_LINE);
        for (i32 y = 8; y < 102; y += 12) mk_decor(arena, 121, y, 2, 6, 0, C_MUTED);
        for (int k = 0; k < 5; k++) {
            s->snl_in[k]  = mk_decor(arena, 90, 20, 7, 7, 3, C_GOLD);
            s->snl_out[k] = mk_decor(arena, 140, 80, 7, 7, 3, C_CYAN);
        }

        lv_obj_t *c = mk_decor(s->view, 6, 148, 244, 126, 20, C_CARD);
        s->l1 = mk_text(c, 0,  6, 244, FT_SMALL, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 34, 244, FT_SMALL, C_MUTED, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 62, 244, FT_SMALL, C_GOLD,  ALIGN_CENTER, "");
        s->l4 = mk_text(c, 0, 90, 244, FT_BTN,   C_CYAN,  ALIGN_CENTER, "");

        mk_pill(s->view,   6, 282, 118, "Meio 1", 0, snl_m1_cb, s);
        mk_pill(s->view, 132, 282, 118, "Meio 2", 0, snl_m2_cb, s);
        mk_pill(s->view,   6, 340, 244, "Angulo Inc.", 0, snl_ang_cb, s);
        update_snl(s);
        return;
    }

    if (page == PAGE_KEP) {
        s->kep_t0 = lv_tick_get();
        s->l5 = mk_text(s->view, 0, 4, 256, FT_SMALL, C_GREEN, ALIGN_CENTER, "");
        lv_obj_t *arena = mk_decor(s->view, 6, 32, 244, 114, 20, C_SPACE);
        for (int k = 0; k < 12; k++) s->kep_ring[k] = mk_decor(arena, 120, 54, 4, 4, 2, C_LINE);
        /* Earth */
        lv_obj_t *earth = mk_decor(arena, 106, 41, 32, 32, 16, C_RIM_BLU);
        mk_decor(earth, 7, 8, 12, 10, 5, C_GREEN);
        mk_decor(earth, 16, 18, 9, 8, 4, C_GREEN);
        /* Satellite */
        s->kep_sat = mk_decor(arena, 150, 52, 10, 10, 5, C_GOLD);

        lv_obj_t *c = mk_decor(s->view, 6, 154, 244, 168, 20, C_CARD);
        s->l1 = mk_text(c, 0,  16, 244, FT_BTN,   C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0,  64, 244, FT_GAMES, C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 118, 244, FT_BTN,   C_GOLD,  ALIGN_CENTER, "");

        mk_pill(s->view,   6, 336, 118, "- Orbita", 0, kep_m, s);
        mk_pill(s->view, 132, 336, 118, "+ Orbita", 0, kep_p, s);
        update_kep(s);
        animate_kep(s);
        return;
    }

    if (page == PAGE_LOR) {
        mk_text(s->view, 0, 4, 256, FT_SMALL, C_PURPLE, ALIGN_CENTER, "Relatividade");
        lv_obj_t *arena = mk_decor(s->view, 6, 32, 244, 92, 20, C_SPACE);
        mk_text(arena, 0, 4, 244, FT_SMALL, C_MUTED, ALIGN_CENTER, "Repouso vs v");
        mk_decor(arena, 32, 28, 180, 18, 9, C_LINE);
        s->lor_ship = mk_decor(arena, 32, 54, 180, 22, 11, C_CYAN);

        lv_obj_t *c = mk_decor(s->view, 6, 134, 244, 188, 20, C_CARD);
        s->l1 = mk_text(c, 0,  12, 244, FT_BTN,   C_WHITE,  ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0,  54, 244, FT_GAMES, C_PURPLE, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 104, 244, FT_BTN,   C_CYAN,   ALIGN_CENTER, "");
        s->l4 = mk_text(c, 0, 146, 244, FT_SMALL, C_GOLD,   ALIGN_CENTER, "");

        mk_pill(s->view,   6, 336, 118, "- %c", 0, lor_m, s);
        mk_pill(s->view, 132, 336, 118, "+ %c", 0, lor_p, s);
        update_lor(s);
        return;
    }

    /* PAGE_DB */
    mk_text(s->view, 0, 4, 256, FT_SMALL, C_GOLD, ALIGN_CENTER, "Ondas & dB");
    lv_obj_t *arena = mk_decor(s->view, 6, 32, 244, 96, 20, C_PANEL);
    for (int k = 0; k < 9; k++) s->db_bars[k] = mk_decor(arena, 18 + k * 24, 46, 16, 40, 5, C_GREEN);

    lv_obj_t *c = mk_decor(s->view, 6, 136, 244, 136, 20, C_CARD);
    s->l1 = mk_text(c, 0,  10, 244, FT_SMALL, C_MUTED, ALIGN_CENTER, "");
    s->l2 = mk_text(c, 0,  42, 244, FT_POINT, C_GREEN, ALIGN_CENTER, "");
    s->l3 = mk_text(c, 0,  98, 244, FT_SMALL, C_WHITE, ALIGN_CENTER, "");

    mk_pill(s->view,   6, 282, 118, "-10 dB", 0, db_src_m, s);
    mk_pill(s->view, 132, 282, 118, "+10 dB", 0, db_src_p, s);
    mk_pill(s->view,   6, 340, 244, "Distancia (x2)", 0, db_dist_cb, s);
    update_db(s);
    animate_db(s);
}

static void fispro_tick(lv_timer_t *t) {
    FisPro *s = (FisPro *)timer_user_data(t);
    if (s->next_page != PAGE_NONE) { build_page(s, s->next_page); return; }
    if (s->page == PAGE_KEP) animate_kep(s);
    else if (s->page == PAGE_DB) animate_db(s);
}

static void *fispro_create(lv_obj_t *root) {
    FisPro *s = (FisPro *)app_malloc(sizeof(FisPro));
    if (!s) return 0;
    fill8(s, 0, sizeof(FisPro));
    s->view = mk_root(root);
    lv_obj_clear_flag(s->view, FL_CLICKABLE);
    s->next_page = PAGE_NONE;

    s->emp_liq = 0; s->emp_v_l = 20; s->emp_m_kg = 12;
    s->dil_mat = 0; s->dil_l0 = 10; s->dil_dt = 100;
    s->snl_m1 = 0; s->snl_m2 = 1; s->snl_ang_idx = 2; /* Ar -> Agua @ 45 deg */
    s->kep_idx = 0; /* ISS */
    s->lor_idx = 4; /* 80% c */
    s->db_src = 90; s->db_step = 1; /* 90 dB @ 2m -> 84 dB */

    build_page(s, PAGE_MENU1);
    s->timer = lv_timer_create(fispro_tick, 50, s);
    return s;
}

static int fispro_back(void *st) {
    FisPro *s = (FisPro *)st;
    if (s->page >= PAGE_EMP) { request_page(s, s->last_menu); return 1; }
    return 0;
}

static void fispro_destroy(void *st) {
    FisPro *s = (FisPro *)st;
    if (s->timer) { lv_timer_del(s->timer); s->timer = 0; }
    app_free(s);
}

APP_EXPORT(fisica_pro, "FisicaPro", 0, fispro_create, fispro_back, fispro_destroy)
