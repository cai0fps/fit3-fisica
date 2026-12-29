/* SPDX-License-Identifier: Apache-2.0 */
/* fisica_hub.c v3: 16-in-1 Physics toolkit (.f3x) for Samsung Galaxy Fit3 (SM-R390, R390XXU0AZA3).
 *
 * Menu 1/3: Temp C/F/K | Unidades | Lab Timer | Espectro nm | Const / Ohm
 * Menu 2/3: Trovao (Som) | Pendulo Sim | Resistor | Energia E/P | Planetas | Doppler
 * Menu 3/3: Lanc. Obliq | Calorimetria | Optica Gauss | Gases PV=nRT | Serie/Paral.
 *
 * Rules: freestanding C, no globals, no libc/libgcc, 32-bit math only, ASCII-only glyphs.
 */
#include "ui.h"

typedef unsigned long long u64;

#define BAT_KVB_READ(key, buf, len, idx) F(0x2c0eaeec, i32, (u32, void *, u32, u32))(key, buf, len, idx)

#define C_CYAN   0x5e7f
#define C_GREEN  0x3666
#define C_ORANGE 0xfc08
#define C_PURPLE 0xb39f
#define C_YELLOW 0xffe0
#define C_BROWN  0xa280
#define C_RED    0xf800
#define C_GREY   0x8410

enum {
    PAGE_MENU1 = 0,
    PAGE_MENU2 = 1,
    PAGE_MENU3 = 2,
    PAGE_TEMP  = 3,
    PAGE_UNIT  = 4,
    PAGE_LAB   = 5,
    PAGE_SPEC  = 6,
    PAGE_CONS  = 7,
    PAGE_THUN  = 8,
    PAGE_PSIM  = 9,
    PAGE_RES   = 10,
    PAGE_ENG   = 11,
    PAGE_PLAN  = 12,
    PAGE_DOPP  = 13,
    PAGE_PROJ  = 14,
    PAGE_CAL   = 15,
    PAGE_OPT   = 16,
    PAGE_GAS   = 17,
    PAGE_REQ   = 18,
    PAGE_NONE  = 0xff
};

typedef struct {
    u8 page, next_page, last_menu;
    u8 unit_mode, lab_mode, lab_run, cons_page, ohm_sel;
    i32 temp_c_x10, unit_val;
    u32 lab_start, lab_ms, pend_n, pend_first, pend_last;
    i32 spec_nm, ohm_v_x10, ohm_r;

    /* Thunder */
    u8 thun_run;
    u32 thun_start, thun_ms;

    /* Pendulum sim (7-dot anchored string + bob on true circular arc) */
    u8 psim_idx;
    u32 psim_t0;
    lv_obj_t *psim_bob, *psim_str[7];

    /* Resistor */
    u8 res_b1, res_b2, res_mul, res_sel;
    lv_obj_t *res_sw[3];

    /* Energy */
    u8 eng_sel;
    i32 eng_m, eng_v, eng_h;

    /* Planets */
    u8 plan_idx;
    i32 plan_mass;

    /* Doppler */
    u8 dopp_sel; /* 0=freq, 1=speed */
    i32 dopp_f, dopp_v; /* Hz, m/s */

    /* Projectile */
    u8 proj_ang_idx; /* 0..4 -> 15,30,45,60,75 */
    i32 proj_v0;     /* m/s */
    lv_obj_t *proj_dots[7];

    /* Calorimetry */
    u8 cal_mat, cal_sel; /* mat: 0=Agua 1=Alum 2=Ferro 3=Cobre */
    i32 cal_m, cal_dt;   /* g, C */

    /* Optics Gauss */
    u8 opt_sel; /* 0=f, 1=p */
    i32 opt_f, opt_p; /* cm */

    /* Ideal Gas PV=nRT */
    u8 gas_sel; /* 0=n(x10), 1=V(L), 2=T(K) */
    i32 gas_n_x10, gas_v, gas_t;

    /* Series/Parallel resistors */
    u8 req_sel; /* 0=R1, 1=R2 */
    i32 req_r1, req_r2;

    lv_obj_t *view;
    lv_timer_t *timer;
    lv_obj_t *l1, *l2, *l3, *l4, *swatch, *lt_toggle;
    char t1[TXT_MAX], t2[TXT_MAX], t3[TXT_MAX], t4[TXT_MAX], tt_toggle[TXT_MAX];
} Fisica;

/* ---- math & formatting helpers (zero libc/libgcc) ---- */
static u32 read_u32_le(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}
static i32 f32_bits_to_x10(u32 bits) {
    u32 sign = bits >> 31, raw_exp = (bits >> 23) & 0xffu;
    if (raw_exp == 0 || raw_exp == 0xffu) return 250;
    i32 exp = (i32)raw_exp - 127;
    if (exp < -16 || exp > 16) return 250;
    u64 mant = (u64)((bits & 0x7fffffu) | 0x800000u) * 10ULL;
    i32 shift = exp - 23;
    u64 val = (shift >= 0) ? (mant << shift) : ((mant + (1ULL << ((u32)(-shift) - 1))) >> (u32)(-shift));
    return sign ? -(i32)val : (i32)val;
}
static char *put_i32(char *b, i32 v) {
    if (v < 0) { *b++ = '-'; return putn(b, (u32)(-v), 1); }
    return putn(b, (u32)v, 1);
}
static char *fmt_fix(char *b, i32 v, u32 div, int frac, const char *suf) {
    if (v < 0) { *b++ = '-'; v = -v; }
    u32 uv = (u32)v;
    b = putn(b, uv / div, 1); *b++ = '.'; b = putn(b, uv % div, frac);
    return put(b, suf);
}
static u16 rgb565(u32 r, u32 g, u32 b) {
    if (r > 255) r = 255;
    if (g > 255) g = 255;
    if (b > 255) b = 255;
    return (u16)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}
static u16 nm_to_rgb565(i32 nm) {
    u32 r = 0, g = 0, b = 0;
    if (nm < 440)      { r = (u32)((440 - nm) * 255 / 40); b = 255; }
    else if (nm < 490) { g = (u32)((nm - 440) * 255 / 50); b = 255; }
    else if (nm < 510) { g = 255; b = (u32)((510 - nm) * 255 / 20); }
    else if (nm < 580) { r = (u32)((nm - 510) * 255 / 70); g = 255; }
    else if (nm < 645) { r = 255; g = (u32)((645 - nm) * 255 / 65); }
    else               { r = 255; }
    return rgb565(r, g, b);
}
static u16 res_color(u8 i) {
    switch (i) {
        case 0: return C_BLACK; case 1: return C_BROWN; case 2: return C_RED;
        case 3: return C_ORANGE; case 4: return C_YELLOW; case 5: return C_GREEN;
        case 6: return C_BTN; case 7: return C_PURPLE; case 8: return C_GREY;
        default: return C_WHITE;
    }
}
static const char *res_name(u8 i) {
    switch (i) {
        case 0: return "Preto"; case 1: return "Marrom"; case 2: return "Verm";
        case 3: return "Laranj"; case 4: return "Amarel"; case 5: return "Verde";
        case 6: return "Azul"; case 7: return "Violet"; case 8: return "Cinza";
        default: return "Branco";
    }
}
static u32 psim_period_ms(u8 i) {
    switch (i) {
        case 0: return 1003u; case 1: return 1419u; case 2: return 1737u;
        case 3: return 2006u; case 4: return 2243u; case 5: return 2457u;
        case 6: return 2654u; default: return 2837u;
    }
}
/* Smooth parabolic sine approximation for phase ph in 0..999 -> -1000..+1000.
 * Zero velocity at turning points (ph=250, 750) and max speed through bottom (ph=0, 500). */
static i32 smooth_sin_x1000(u32 ph) {
    ph %= 1000u;
    i32 sign = 1;
    if (ph >= 500u) { ph -= 500u; sign = -1; }
    i32 u = (i32)ph;
    i32 y = (4 * u * (500 - u)) / 250;
    return sign * y;
}
static i32 isqrt_u32(u32 n) {
    if (n == 0) return 0;
    u32 x = n, y = (x + 1u) >> 1;
    while (y < x) { x = y; y = (x + n / x) >> 1; }
    return (i32)x;
}

static const char *plan_name(u8 i) {
    switch (i) {
        case 0: return "Lua"; case 1: return "Marte"; case 2: return "Venus";
        case 3: return "Terra"; case 4: return "Saturn"; default: return "Jupit.";
    }
}
static u32 plan_g_x100(u8 i) {
    switch (i) {
        case 0: return 162u; case 1: return 372u; case 2: return 887u;
        case 3: return 981u; case 4: return 1044u; default: return 2479u;
    }
}
static const char *cal_name(u8 i) {
    switch (i) {
        case 0: return "Agua"; case 1: return "Alum"; case 2: return "Ferro"; default: return "Cobre";
    }
}
/* specific heat in J/(kg*K) */
static u32 cal_c_val(u8 i) {
    switch (i) {
        case 0: return 4186u; case 1: return 900u; case 2: return 450u; default: return 385u;
    }
}
/* projectile angle lookup: 15,30,45,60,75 deg */
static u32 proj_deg(u8 i)    { return (u32)(i + 1) * 15u; }
static u32 proj_sin_x1000(u8 i) {
    switch (i) { case 0: return 259u; case 1: return 500u; case 2: return 707u; case 3: return 866u; default: return 966u; }
}
static u32 proj_sin2_x1000(u8 i) {
    switch (i) { case 0: return 500u; case 1: return 866u; case 2: return 1000u; case 3: return 866u; default: return 500u; }
}

static void request_page(Fisica *s, u8 page) { s->next_page = page; }
static void build_page(Fisica *s, u8 page);

/* ---- updaters ---- */
static void update_temp(Fisica *s) {
    char b[TXT_MAX];
    if (s->temp_c_x10 < -2730) s->temp_c_x10 = -2730;
    if (s->temp_c_x10 > 5000)  s->temp_c_x10 = 5000;
    fmt_fix(b, s->temp_c_x10, 10, 1, " C");                 set_txt(s->l1, s->t1, b);
    fmt_fix(b, (s->temp_c_x10 * 9) / 5 + 320, 10, 1, " F"); set_txt(s->l2, s->t2, b);
    fmt_fix(b, s->temp_c_x10 + 2731, 10, 1, " K");          set_txt(s->l3, s->t3, b);
}

static void update_unit(Fisica *s) {
    char b[TXT_MAX];
    if (s->unit_val < 0) s->unit_val = 0;
    if (s->unit_val > 9999) s->unit_val = 9999;
    i32 v = s->unit_val;
    if (s->unit_mode == 0) {
        set_txt(s->l4, s->t4, "Velocidade");
        char *p = putn(b, (u32)v, 1); put(p, " km/h"); set_txt(s->l1, s->t1, b);
        fmt_fix(b, (v * 100) / 36, 10, 1, " m/s");      set_txt(s->l2, s->t2, b);
        fmt_fix(b, (v * 621) / 100, 10, 1, " mph");     set_txt(s->l3, s->t3, b);
    } else if (s->unit_mode == 1) {
        set_txt(s->l4, s->t4, "Pressao");
        char *p = putn(b, (u32)v, 1); put(p, " hPa");   set_txt(s->l1, s->t1, b);
        fmt_fix(b, (v * 1000) / 1013, 1000, 3, " atm"); set_txt(s->l2, s->t2, b);
        fmt_fix(b, (v * 750) / 100, 10, 1, " mmHg");    set_txt(s->l3, s->t3, b);
    } else {
        set_txt(s->l4, s->t4, "Energia");
        char *p = putn(b, (u32)v, 1); put(p, " J");      set_txt(s->l1, s->t1, b);
        fmt_fix(b, (v * 10000) / 4184, 10, 1, " cal");   set_txt(s->l2, s->t2, b);
        fmt_fix(b, (v * 1000) / 4184, 1000, 3, " kcal"); set_txt(s->l3, s->t3, b);
    }
}

static void update_lab(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->lab_mode == 0) {
        set_txt(s->l4, s->t4, "Queda Livre");
        u32 ms = s->lab_run ? (lv_tick_get() - s->lab_start) : s->lab_ms;
        fmt_fix(b, (i32)(ms / 10), 100, 2, " s"); set_txt(s->l1, s->t1, b);
        u32 t_cs = ms / 10u;
    if (t_cs > 3000u) t_cs = 3000u;
        u32 h_cm = (t_cs <= 2500u) ? ((t_cs * t_cs) / 1000u) * 49u + (((t_cs * t_cs) % 1000u) * 49u) / 1000u : 99999u;
    if (h_cm < 99999u) { p = put(b, "h: "); fmt_fix(p, (i32)h_cm, 100, 2, " m"); } else { put(b, "h: >999 m"); }
        set_txt(s->l2, s->t2, b);
        p = put(b, "v: "); fmt_fix(p, (i32)((981u * t_cs) / 1000u), 10, 1, " m/s"); set_txt(s->l3, s->t3, b);
        set_txt(s->lt_toggle, s->tt_toggle, s->lab_run ? "Parar" : "Iniciar");
    } else {
        set_txt(s->l4, s->t4, "Pendulo");
        p = put(b, "Osc: "); putn(p, s->pend_n, 1); set_txt(s->l1, s->t1, b);
    if (s->pend_n >= 2 && s->pend_last > s->pend_first) {
            u32 pm = (s->pend_last - s->pend_first) / (s->pend_n - 1);
    if (!pm) pm = 1;
            p = put(b, "T: "); fmt_fix(p, (i32)(pm / 10), 100, 2, " s"); set_txt(s->l2, s->t2, b);
            p = put(b, "f: "); fmt_fix(p, (i32)(100000u / pm), 100, 2, " Hz"); set_txt(s->l3, s->t3, b);
        } else { set_txt(s->l2, s->t2, "T: --.-- s"); set_txt(s->l3, s->t3, "f: --.-- Hz"); }
        set_txt(s->lt_toggle, s->tt_toggle, "Bateu!");
    }
}

static void update_spec(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->spec_nm < 400) s->spec_nm = 400;
    if (s->spec_nm > 700) s->spec_nm = 700;
    i32 nm = s->spec_nm;
    set_bg_color(s->swatch, nm_to_rgb565(nm));
    p = put_i32(b, nm); put(p, " nm"); set_txt(s->l1, s->t1, b);
    p = put_i32(b, 299792 / nm); put(p, " THz"); set_txt(s->l2, s->t2, b);
    fmt_fix(b, 123984 / nm, 100, 2, " eV"); set_txt(s->l3, s->t3, b);
    set_txt(s->l4, s->t4, (nm < 450) ? "Violeta" : (nm < 495) ? "Azul" : (nm < 570) ? "Verde" :
                          (nm < 590) ? "Amarelo" : (nm < 620) ? "Laranja" : "Vermelho");
}

static void update_cons(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->cons_page == 0) {
        set_txt(s->l4, s->t4, "Const. 1/2");
        set_txt(s->l1, s->t1, "g = 9.81 m/s2"); set_txt(s->l2, s->t2, "c = 3e8 m/s"); set_txt(s->l3, s->t3, "h = 6.63e-34");
    } else if (s->cons_page == 1) {
        set_txt(s->l4, s->t4, "Const. 2/2");
        set_txt(s->l1, s->t1, "R = 8.31 J/mK"); set_txt(s->l2, s->t2, "NA = 6.02e23"); set_txt(s->l3, s->t3, "e = 1.6e-19 C");
    } else if (s->cons_page == 2) {
        set_txt(s->l4, s->t4, "Formulas");
        set_txt(s->l1, s->t1, "V = R * I"); set_txt(s->l2, s->t2, "Ec = m*v2 / 2"); set_txt(s->l3, s->t3, "Q = m*c*dT");
    } else {
        set_txt(s->l4, s->t4, "Lei de Ohm");
    if (s->ohm_v_x10 < 1) s->ohm_v_x10 = 1;
    if (s->ohm_v_x10 > 5000) s->ohm_v_x10 = 5000;
    if (s->ohm_r < 1) s->ohm_r = 1;
    if (s->ohm_r > 10000) s->ohm_r = 10000;
        p = put(b, s->ohm_sel == 0 ? "> " : "  "); fmt_fix(p, s->ohm_v_x10, 10, 1, " V"); set_txt(s->l1, s->t1, b);
        p = put(b, s->ohm_sel == 1 ? "> " : "  "); p = put_i32(p, s->ohm_r); put(p, " ohm"); set_txt(s->l2, s->t2, b);
        u32 i_ma = ((u32)s->ohm_v_x10 * 100u) / (u32)s->ohm_r;
        /* P in mW = V_x10 * i_ma / 10; split to avoid u32 overflow up to 500V / 1ohm (250 kW) */
        u32 p_mw = (i_ma / 10u) * (u32)s->ohm_v_x10 + ((i_ma % 10u) * (u32)s->ohm_v_x10) / 10u;
        if (i_ma < 1000u) { p = putn(b, i_ma, 1); p = put(p, "mA "); }
        else              { p = fmt_fix(b, (i32)(i_ma / 100u), 10, 1, "A "); }
        if (p_mw < 1000u)        { p = putn(p, p_mw, 1); put(p, "mW"); }
        else if (p_mw < 1000000u){ fmt_fix(p, (i32)(p_mw / 100u), 10, 1, "W"); }
        else                     { fmt_fix(p, (i32)(p_mw / 100000u), 10, 1, "kW"); }
        set_txt(s->l3, s->t3, b);
    }
}

static void update_thun(Fisica *s) {
    char b[TXT_MAX]; char *p;
    u32 ms = s->thun_run ? (lv_tick_get() - s->thun_start) : s->thun_ms;
    if (ms > 600000u) ms = 600000u;
    fmt_fix(b, (i32)(ms / 10), 100, 2, " s"); set_txt(s->l1, s->t1, b);
    u32 dist_m = (ms * 343u) / 1000u;
    if (dist_m < 1000u) { p = putn(b, dist_m, 1); put(p, " m"); }
    else { fmt_fix(b, (i32)(dist_m / 10u), 100, 2, " km"); }
    set_txt(s->l2, s->t2, b);
    set_txt(s->l3, s->t3, (dist_m < 1500u && dist_m > 0u) ? "Perto!" : "v = 343 m/s");
    set_txt(s->lt_toggle, s->tt_toggle, s->thun_run ? "Trovao!" : "Raio!");
}

static void update_psim(Fisica *s) {
    char b[TXT_MAX]; char *p;
    u32 l_cm = (u32)(s->psim_idx + 1) * 25u, t_ms = psim_period_ms(s->psim_idx);
    p = put(b, "L: "); fmt_fix(p, (i32)l_cm, 100, 2, " m"); set_txt(s->l1, s->t1, b);
    p = put(b, "T: "); fmt_fix(p, (i32)(t_ms / 10u), 100, 2, " s"); set_txt(s->l2, s->t2, b);
    p = put(b, "f: "); fmt_fix(p, (i32)(100000u / t_ms), 100, 2, " Hz"); set_txt(s->l3, s->t3, b);
}

static void animate_psim(Fisica *s) {
    if (!s->psim_bob) return;
    u32 t_ms = psim_period_ms(s->psim_idx);
    u32 phase_ms = (lv_tick_get() - s->psim_t0) % t_ms;
    i32 s_val = smooth_sin_x1000((phase_ms * 1000u) / t_ms); /* -1000..+1000 */
    i32 r_px = 52 + (i32)(s->psim_idx * 7u);                 /* string length: 52..101 px */
    i32 px = 122, py = 18;
    i32 dx = (r_px * 62 * s_val) / 100000;                   /* R * sin(theta), max ~38 deg */
    u32 r2 = (u32)(r_px * r_px);
    u32 dx2 = (u32)(dx * dx);
    i32 dy = (dx2 < r2) ? isqrt_u32(r2 - dx2) : 0;           /* R * cos(theta): true circular arc! */
    i32 bx = px + dx;
    i32 by = py + dy;
    for (int k = 0; k < 7; k++) {
        if (!s->psim_str[k]) continue;
        i32 sx = px + ((bx - px) * (k + 1)) / 8 - 2;
        i32 sy = py + ((by - py) * (k + 1)) / 8 - 2;
        lv_obj_set_pos(s->psim_str[k], sx, sy);
    }
    lv_obj_set_pos(s->psim_bob, bx - 13, by - 13);
}

static void update_res(Fisica *s) {
    char b[TXT_MAX]; char *p;
    set_bg_color(s->res_sw[0], res_color(s->res_b1));
    set_bg_color(s->res_sw[1], res_color(s->res_b2));
    set_bg_color(s->res_sw[2], res_color(s->res_mul));
    u32 base = (u32)s->res_b1 * 10u + (u32)s->res_b2;
    u8 m = s->res_mul;
    if (m == 0)      { p = putn(b, base, 1); put(p, " ohm"); }
    else if (m == 1) { p = putn(b, base * 10u, 1); put(p, " ohm"); }
    else if (m == 2) { fmt_fix(b, (i32)base, 10, 1, " kohm"); }
    else if (m == 3) { p = putn(b, base, 1); put(p, " kohm"); }
    else if (m == 4) { p = putn(b, base * 10u, 1); put(p, " kohm"); }
    else if (m == 5) { fmt_fix(b, (i32)base, 10, 1, " Mohm"); }
    else             { p = putn(b, base, 1); put(p, " Mohm"); }
    set_txt(s->l1, s->t1, b);
    p = put(b, (s->res_sel == 0) ? "F1: " : (s->res_sel == 1 ? "F2: " : "Mx: "));
    put(p, res_name((s->res_sel == 0) ? s->res_b1 : (s->res_sel == 1 ? s->res_b2 : s->res_mul)));
    set_txt(s->l2, s->t2, b);
}

static void update_eng(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->eng_m < 1) s->eng_m = 1;
    if (s->eng_m > 500) s->eng_m = 500;
    if (s->eng_v < 0) s->eng_v = 0;
    if (s->eng_v > 200) s->eng_v = 200;
    if (s->eng_h < 0) s->eng_h = 0;
    if (s->eng_h > 500) s->eng_h = 500;
    p = put(b, s->eng_sel == 0 ? ">m:" : "m:"); p = put_i32(p, s->eng_m); p = put(p, "kg ");
    p = put(p, s->eng_sel == 1 ? ">v:" : "v:"); p = put_i32(p, s->eng_v); set_txt(s->l1, s->t1, b);
    p = put(b, s->eng_sel == 2 ? ">h:" : "h:"); p = put_i32(p, s->eng_h); put(p, " m"); set_txt(s->l2, s->t2, b);
    u32 ec = ((u32)s->eng_m * (u32)s->eng_v * (u32)s->eng_v) / 2u;
    u32 ep = ((u32)s->eng_m * 981u * (u32)s->eng_h) / 100u;
    if (ec < 100000u) { p = put(b, "Ec:"); p = putn(p, ec, 1); put(p, " J"); }
    else              { p = put(b, "Ec:"); p = putn(p, ec / 1000u, 1); put(p, " kJ"); }
    set_txt(s->l3, s->t3, b);
    if (ep < 100000u) { p = put(b, "Ep:"); p = putn(p, ep, 1); put(p, " J"); }
    else              { p = put(b, "Ep:"); p = putn(p, ep / 1000u, 1); put(p, " kJ"); }
    set_txt(s->l4, s->t4, b);
}

static void update_plan(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->plan_mass < 1) s->plan_mass = 1;
    if (s->plan_mass > 300) s->plan_mass = 300;
    u32 g = plan_g_x100(s->plan_idx);
    set_txt(s->l4, s->t4, plan_name(s->plan_idx));
    p = put(b, "g: "); fmt_fix(p, (i32)g, 100, 2, " m/s2"); set_txt(s->l1, s->t1, b);
    p = put(b, "m: "); p = put_i32(p, s->plan_mass); put(p, " kg"); set_txt(s->l2, s->t2, b);
    u32 weight_x10 = ((u32)s->plan_mass * g) / 10u;
    p = put(b, "P: "); fmt_fix(p, (i32)weight_x10, 10, 1, " N"); set_txt(s->l3, s->t3, b);
}

static void update_dopp(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->dopp_f < 50) s->dopp_f = 50;
    if (s->dopp_f > 5000) s->dopp_f = 5000;
    if (s->dopp_v < 0) s->dopp_v = 0;
    if (s->dopp_v > 300) s->dopp_v = 300;
    u32 c = 343u, v = (u32)s->dopp_v, f = (u32)s->dopp_f;
    u32 f_app = (f * c) / (c - v);
    u32 f_rec = (f * c) / (c + v);
    p = put(b, s->dopp_sel == 0 ? ">f:" : " f:"); p = putn(p, f, 1); put(p, " Hz"); set_txt(s->l1, s->t1, b);
    p = put(b, s->dopp_sel == 1 ? ">v:" : " v:"); p = putn(p, v, 1); put(p, " m/s"); set_txt(s->l2, s->t2, b);
    p = put(b, "Aprox:"); p = putn(p, f_app, 1); put(p, "Hz"); set_txt(s->l3, s->t3, b);
    p = put(b, "Afast:"); p = putn(p, f_rec, 1); put(p, "Hz"); set_txt(s->l4, s->t4, b);
}

static void update_proj(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->proj_v0 < 5) s->proj_v0 = 5;
    if (s->proj_v0 > 60) s->proj_v0 = 60;
    u32 ang = proj_deg(s->proj_ang_idx);
    u32 s1 = proj_sin_x1000(s->proj_ang_idx);
    u32 s2 = proj_sin2_x1000(s->proj_ang_idx);
    u32 v = (u32)s->proj_v0;
    /* R = v^2 * sin(2a) / 9.81, H = (v*sin(a))^2 / 19.62 */
    u32 r_dm = (v * v * s2) / 981u; /* meters * 10 */
    u32 vs = (v * s1) / 100u;       /* v*sin(a) * 10 */
    u32 h_dm = (vs * vs) / 196u;    /* meters * 10 */
    p = putn(b, ang, 1); p = put(p, "deg "); p = putn(p, v, 1); put(p, "m/s"); set_txt(s->l1, s->t1, b);
    p = put(b, "Alc: "); fmt_fix(p, (i32)r_dm, 10, 1, " m"); set_txt(s->l2, s->t2, b);
    p = put(b, "Hmax: "); fmt_fix(p, (i32)h_dm, 10, 1, " m"); set_txt(s->l3, s->t3, b);
    /* Draw 7 parabola dots inside arena (220 x 70) scaled by angle */
    for (int i = 0; i < 7; i++) {
        if (!s->proj_dots[i]) continue;
        i32 u = i; /* 0..6 */
        i32 x = 14 + u * 34;
        i32 peak = 18 + (i32)(s->proj_ang_idx * 10u); /* higher arc for steeper angle */
        i32 dy = ((u - 3) * (u - 3) * peak) / 9;
        i32 y = (74 - peak) + dy;
        lv_obj_set_pos(s->proj_dots[i], x, y);
    }
}

static void update_cal(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->cal_m < 50) s->cal_m = 50;
    if (s->cal_m > 5000) s->cal_m = 5000;
    if (s->cal_dt < 1) s->cal_dt = 1;
    if (s->cal_dt > 100) s->cal_dt = 100;
    u32 q_j = (((u32)s->cal_m * cal_c_val(s->cal_mat)) / 100u * (u32)s->cal_dt) / 10u;
    set_txt(s->l4, s->t4, cal_name(s->cal_mat));
    p = put(b, s->cal_sel == 0 ? ">m:" : " m:"); p = put_i32(p, s->cal_m); put(p, " g"); set_txt(s->l1, s->t1, b);
    p = put(b, s->cal_sel == 1 ? ">dT:" : " dT:"); p = put_i32(p, s->cal_dt); put(p, " C"); set_txt(s->l2, s->t2, b);
    if (q_j < 100000u) { p = put(b, "Q:"); p = putn(p, q_j, 1); put(p, " J"); }
    else { p = put(b, "Q:"); p = putn(p, q_j / 1000u, 1); put(p, " kJ"); }
    set_txt(s->l3, s->t3, b);
}

static void update_opt(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->opt_f < 2) s->opt_f = 2;
    if (s->opt_f > 50) s->opt_f = 50;
    if (s->opt_p < 2) s->opt_p = 2;
    if (s->opt_p > 100) s->opt_p = 100;
    p = put(b, s->opt_sel == 0 ? ">f:" : " f:"); p = put_i32(p, s->opt_f); put(p, " cm"); set_txt(s->l1, s->t1, b);
    p = put(b, s->opt_sel == 1 ? ">p:" : " p:"); p = put_i32(p, s->opt_p); put(p, " cm"); set_txt(s->l2, s->t2, b);
    i32 denom = s->opt_p - s->opt_f;
    if (denom == 0) {
        set_txt(s->l3, s->t3, "p': Infinito");
        set_txt(s->l4, s->t4, "Impropria");
    } else {
        i32 p_lin_x10 = (s->opt_f * s->opt_p * 10) / denom;
        p = put(b, "p': "); fmt_fix(p, p_lin_x10, 10, 1, "cm"); set_txt(s->l3, s->t3, b);
        set_txt(s->l4, s->t4, (denom > 0) ? "Real / Inv." : "Virt. / Dir.");
    }
}

static void update_gas(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->gas_n_x10 < 1) s->gas_n_x10 = 1;
    if (s->gas_n_x10 > 100) s->gas_n_x10 = 100;
    if (s->gas_v < 1) s->gas_v = 1;
    if (s->gas_v > 100) s->gas_v = 100;
    if (s->gas_t < 100) s->gas_t = 100;
    if (s->gas_t > 1000) s->gas_t = 1000;
    p = put(b, s->gas_sel == 0 ? ">n:" : " n:"); fmt_fix(p, s->gas_n_x10, 10, 1, " mol"); set_txt(s->l1, s->t1, b);
    p = put(b, s->gas_sel == 1 ? ">V:" : "V:"); p = put_i32(p, s->gas_v); p = put(p, "L ");
    p = put(p, s->gas_sel == 2 ? ">T:" : "T:"); p = put_i32(p, s->gas_t); set_txt(s->l2, s->t2, b);
    /* P (kPa) = n * 8.314 * T / V -> P_x10 = (n_x10 * 831 * T) / (V * 100) */
    u32 p_kpa = ((u32)s->gas_n_x10 * 831u * (u32)s->gas_t) / ((u32)s->gas_v * 1000u);
    u32 p_atm_x100 = (p_kpa * 100u) / 101u;
    p = put(b, "P: "); p = putn(p, p_kpa, 1); put(p, " kPa"); set_txt(s->l3, s->t3, b);
    fmt_fix(b, (i32)p_atm_x100, 100, 2, " atm"); set_txt(s->l4, s->t4, b);
}

static void update_req(Fisica *s) {
    char b[TXT_MAX]; char *p;
    if (s->req_r1 < 10) s->req_r1 = 10;
    if (s->req_r1 > 9900) s->req_r1 = 9900;
    if (s->req_r2 < 10) s->req_r2 = 10;
    if (s->req_r2 > 9900) s->req_r2 = 9900;
    p = put(b, s->req_sel == 0 ? ">R1:" : " R1:"); p = put_i32(p, s->req_r1); put(p, "ohm"); set_txt(s->l1, s->t1, b);
    p = put(b, s->req_sel == 1 ? ">R2:" : " R2:"); p = put_i32(p, s->req_r2); put(p, "ohm"); set_txt(s->l2, s->t2, b);
    u32 rser = (u32)(s->req_r1 + s->req_r2);
    u32 rpar = ((u32)s->req_r1 * (u32)s->req_r2) / rser;
    p = put(b, "Ser:"); p = putn(p, rser, 1); put(p, "ohm"); set_txt(s->l3, s->t3, b);
    p = put(b, "Par:"); p = putn(p, rpar, 1); put(p, "ohm"); set_txt(s->l4, s->t4, b);
}

/* ---- event callbacks ---- */
#define MENU_CB(name, pg) \
static void name(lv_event_t *e) { \
    if (lv_event_get_code(e) != EV_CLICKED) return; \
    motor_once(1, 1); request_page((Fisica *)lv_event_get_user_data(e), pg); \
}
MENU_CB(go_m1,   PAGE_MENU1)
MENU_CB(go_m2,   PAGE_MENU2)
MENU_CB(go_m3,   PAGE_MENU3)
MENU_CB(go_temp, PAGE_TEMP)
MENU_CB(go_unit, PAGE_UNIT)
MENU_CB(go_lab,  PAGE_LAB)
MENU_CB(go_spec, PAGE_SPEC)
MENU_CB(go_cons, PAGE_CONS)
MENU_CB(go_thun, PAGE_THUN)
MENU_CB(go_psim, PAGE_PSIM)
MENU_CB(go_res,  PAGE_RES)
MENU_CB(go_eng,  PAGE_ENG)
MENU_CB(go_plan, PAGE_PLAN)
MENU_CB(go_dopp, PAGE_DOPP)
MENU_CB(go_proj, PAGE_PROJ)
MENU_CB(go_cal,  PAGE_CAL)
MENU_CB(go_opt,  PAGE_OPT)
MENU_CB(go_gas,  PAGE_GAS)
MENU_CB(go_req,  PAGE_REQ)

/* Temp */
static void temp_m10(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->temp_c_x10 -= 100; motor_once(1, 1); update_temp(s); } }
static void temp_m1 (lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->temp_c_x10 -= 10;  motor_once(1, 1); update_temp(s); } }
static void temp_p1 (lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->temp_c_x10 += 10;  motor_once(1, 1); update_temp(s); } }
static void temp_p10(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->temp_c_x10 += 100; motor_once(1, 1); update_temp(s); } }
static void temp_bat(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    Fisica *s = (Fisica *)lv_event_get_user_data(e);
    u8 raw[36]; fill8(raw, 0, sizeof(raw));
    if (BAT_KVB_READ(0x30, raw, 36, 0) >= 0) { s->temp_c_x10 = f32_bits_to_x10(read_u32_le(raw + 0x1c)); motor_once(4, 1); update_temp(s); }
}

/* Unit */
static void unit_m10(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->unit_val -= 10; motor_once(1, 1); update_unit(s); } }
static void unit_p10(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->unit_val += 10; motor_once(1, 1); update_unit(s); } }
static void unit_m1 (lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->unit_val -= 1;  motor_once(1, 1); update_unit(s); } }
static void unit_p1 (lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->unit_val += 1;  motor_once(1, 1); update_unit(s); } }
static void unit_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->unit_mode = (u8)((s->unit_mode + 1) % 3); s->unit_val = (s->unit_mode == 1) ? 1013 : 100; motor_once(1, 1); update_unit(s); } }

/* Lab */
static void lab_toggle(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    Fisica *s = (Fisica *)lv_event_get_user_data(e); u32 now = lv_tick_get();
    if (s->lab_mode == 0) { if (!s->lab_run) { s->lab_run = 1; s->lab_start = now; s->lab_ms = 0; } else { s->lab_run = 0; s->lab_ms = now - s->lab_start; } }
    else { if (!s->pend_n) { s->pend_first = now; s->pend_last = now; } else s->pend_last = now; s->pend_n++; }
    motor_once(1, 1); update_lab(s);
}
static void lab_reset(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->lab_run = 0; s->lab_ms = 0; s->pend_n = 0; motor_once(1, 1); update_lab(s); } }
static void lab_switch(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->lab_mode ^= 1; s->lab_run = 0; s->lab_ms = 0; s->pend_n = 0; motor_once(1, 1); update_lab(s); } }

/* Spec & Cons/Ohm */
static void spec_m20(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->spec_nm -= 20; motor_once(1, 1); update_spec(s); } }
static void spec_p20(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->spec_nm += 20; motor_once(1, 1); update_spec(s); } }
static void cons_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->cons_page = (u8)((s->cons_page + 1) % 4); motor_once(1, 1); update_cons(s); } }
static void ohm_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (s->cons_page != 3) s->cons_page = 3; else if (!s->ohm_sel) s->ohm_v_x10 -= 10; else s->ohm_r -= 10; motor_once(1, 1); update_cons(s); } }
static void ohm_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (s->cons_page != 3) s->cons_page = 3; else if (!s->ohm_sel) s->ohm_v_x10 += 10; else s->ohm_r += 10; motor_once(1, 1); update_cons(s); } }
static void ohm_toggle(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->ohm_sel ^= 1; motor_once(1, 1); update_cons(s); } }

/* Thunder & Psim */
static void thun_toggle(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    Fisica *s = (Fisica *)lv_event_get_user_data(e); u32 now = lv_tick_get();
    if (!s->thun_run) { s->thun_run = 1; s->thun_start = now; s->thun_ms = 0; }
    else { s->thun_run = 0; s->thun_ms = now - s->thun_start; motor_once(4, 1); }
    update_thun(s);
}
static void thun_reset(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->thun_run = 0; s->thun_ms = 0; motor_once(1, 1); update_thun(s); } }
static void psim_m(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (s->psim_idx > 0) s->psim_idx--;
    motor_once(1, 1); update_psim(s);
}
static void psim_p(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (s->psim_idx < 7) s->psim_idx++;
    motor_once(1, 1); update_psim(s);
}

/* Resistor & Energy */
static void res_band(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->res_sel = (u8)((s->res_sel + 1) % 3); motor_once(1, 1); update_res(s); } }
static void res_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->res_sel) s->res_b1 = (u8)((s->res_b1 + 9) % 10); else if (s->res_sel == 1) s->res_b2 = (u8)((s->res_b2 + 9) % 10); else s->res_mul = (u8)((s->res_mul + 6) % 7); motor_once(1, 1); update_res(s); } }
static void res_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->res_sel) s->res_b1 = (u8)((s->res_b1 + 1) % 10); else if (s->res_sel == 1) s->res_b2 = (u8)((s->res_b2 + 1) % 10); else s->res_mul = (u8)((s->res_mul + 1) % 7); motor_once(1, 1); update_res(s); } }
static void eng_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->eng_sel = (u8)((s->eng_sel + 1) % 3); motor_once(1, 1); update_eng(s); } }
static void eng_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->eng_sel) s->eng_m--; else if (s->eng_sel == 1) s->eng_v--; else s->eng_h--; motor_once(1, 1); update_eng(s); } }
static void eng_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->eng_sel) s->eng_m++; else if (s->eng_sel == 1) s->eng_v++; else s->eng_h++; motor_once(1, 1); update_eng(s); } }

/* Planets & Doppler */
static void plan_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->plan_idx = (u8)((s->plan_idx + 1) % 6); motor_once(1, 1); update_plan(s); } }
static void plan_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->plan_mass -= 5; motor_once(1, 1); update_plan(s); } }
static void plan_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->plan_mass += 5; motor_once(1, 1); update_plan(s); } }
static void dopp_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->dopp_sel ^= 1; motor_once(1, 1); update_dopp(s); } }
static void dopp_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->dopp_sel) s->dopp_f -= 50; else s->dopp_v -= 5; motor_once(1, 1); update_dopp(s); } }
static void dopp_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->dopp_sel) s->dopp_f += 50; else s->dopp_v += 5; motor_once(1, 1); update_dopp(s); } }

/* Projectile */
static void proj_ang(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->proj_ang_idx = (u8)((s->proj_ang_idx + 1) % 5); motor_once(1, 1); update_proj(s); } }
static void proj_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->proj_v0 -= 5; motor_once(1, 1); update_proj(s); } }
static void proj_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->proj_v0 += 5; motor_once(1, 1); update_proj(s); } }

/* Calorimetry */
static void cal_mat_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->cal_mat = (u8)((s->cal_mat + 1) % 4); motor_once(1, 1); update_cal(s); } }
static void cal_sel_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->cal_sel ^= 1; motor_once(1, 1); update_cal(s); } }
static void cal_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->cal_sel) s->cal_m -= 50; else s->cal_dt -= 5; motor_once(1, 1); update_cal(s); } }
static void cal_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->cal_sel) s->cal_m += 50; else s->cal_dt += 5; motor_once(1, 1); update_cal(s); } }

/* Optics */
static void opt_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->opt_sel ^= 1; motor_once(1, 1); update_opt(s); } }
static void opt_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->opt_sel) s->opt_f -= 2; else s->opt_p -= 2; motor_once(1, 1); update_opt(s); } }
static void opt_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->opt_sel) s->opt_f += 2; else s->opt_p += 2; motor_once(1, 1); update_opt(s); } }

/* Gas */
static void gas_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->gas_sel = (u8)((s->gas_sel + 1) % 3); motor_once(1, 1); update_gas(s); } }
static void gas_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->gas_sel) s->gas_n_x10 -= 5; else if (s->gas_sel == 1) s->gas_v -= 2; else s->gas_t -= 25; motor_once(1, 1); update_gas(s); } }
static void gas_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->gas_sel) s->gas_n_x10 += 5; else if (s->gas_sel == 1) s->gas_v += 2; else s->gas_t += 25; motor_once(1, 1); update_gas(s); } }

/* Series/Parallel */
static void req_next(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e); s->req_sel ^= 1; motor_once(1, 1); update_req(s); } }
static void req_m(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->req_sel) s->req_r1 -= 50; else s->req_r2 -= 50; motor_once(1, 1); update_req(s); } }
static void req_p(lv_event_t *e) { if (lv_event_get_code(e) == EV_CLICKED) { Fisica *s = (Fisica *)lv_event_get_user_data(e);
    if (!s->req_sel) s->req_r1 += 50; else s->req_r2 += 50; motor_once(1, 1); update_req(s); } }

static void menu_row_h(lv_obj_t *root, i32 y, i32 h, u16 accent, const char *label, void (*cb)(lv_event_t *), Fisica *s) {
    lv_obj_t *b = mk_box(root, 8, y, 240, h, 14, C_CARD);
    lv_obj_t *ac = mk_box(b, 12, (h - 24) / 2, 7, 24, 3, accent);
    lv_obj_clear_flag(ac, FL_CLICKABLE);
    mk_text(b, 28, (h - 28) / 2, 200, FT_BTN, C_WHITE, ALIGN_LEFT, label);
    lv_obj_add_event_cb(b, cb, 0, s);
}

static void build_page(Fisica *s, u8 page) {
    s->page = page;
    s->next_page = PAGE_NONE;
    if (page <= PAGE_MENU3) s->last_menu = page;
    s->t1[0] = s->t2[0] = s->t3[0] = s->t4[0] = s->tt_toggle[0] = 0;
    s->l1 = s->l2 = s->l3 = s->l4 = s->swatch = s->lt_toggle = 0;
    s->psim_bob = 0;
    for (int i = 0; i < 7; i++) s->psim_str[i] = 0;
    s->res_sw[0] = s->res_sw[1] = s->res_sw[2] = 0;
    for (int i = 0; i < 7; i++) s->proj_dots[i] = 0;
    s->lab_run = 0; s->thun_run = 0;
    lv_obj_clean(s->view);
    if (page == PAGE_MENU1) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "Fisica 1/3");
        menu_row_h(s->view,  36, 54, C_ORANGE, "Temp C/F/K",  go_temp, s);
        menu_row_h(s->view,  96, 54, C_CYAN,   "Unidades",    go_unit, s);
        menu_row_h(s->view, 156, 54, C_GREEN,  "Lab Timer",   go_lab,  s);
        menu_row_h(s->view, 216, 54, C_PURPLE, "Espectro nm", go_spec, s);
        menu_row_h(s->view, 276, 54, C_SERVE,  "Const / Ohm", go_cons, s);
        mk_pill(s->view, 8, 342, 240, "Pag 2 >>", 0, go_m2, s);
        return;
    }
    if (page == PAGE_MENU2) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "Fisica 2/3");
        menu_row_h(s->view,  34, 46, C_YELLOW, "Trovao (Som)", go_thun, s);
        menu_row_h(s->view,  85, 46, C_GREEN,  "Pendulo Sim",  go_psim, s);
        menu_row_h(s->view, 136, 46, C_ORANGE, "Resistor",     go_res,  s);
        menu_row_h(s->view, 187, 46, C_CYAN,   "Energia E/P",  go_eng,  s);
        menu_row_h(s->view, 238, 46, C_PURPLE, "Planetas",     go_plan, s);
        menu_row_h(s->view, 289, 46, C_RED,    "Doppler",      go_dopp, s);
        mk_pill(s->view,   6, 344, 118, "<< 1", 0, go_m1, s);
        mk_pill(s->view, 132, 344, 118, "3 >>", 0, go_m3, s);
        return;
    }
    if (page == PAGE_MENU3) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "Fisica 3/3");
        menu_row_h(s->view,  36, 54, C_GREEN,  "Lanc. Obliq",  go_proj, s);
        menu_row_h(s->view,  96, 54, C_ORANGE, "Calorimetria", go_cal,  s);
        menu_row_h(s->view, 156, 54, C_PURPLE, "Optica Gauss", go_opt,  s);
        menu_row_h(s->view, 216, 54, C_CYAN,   "Gases PV=nRT", go_gas,  s);
        menu_row_h(s->view, 276, 54, C_SERVE,  "Serie/Paral.", go_req,  s);
        mk_pill(s->view, 8, 342, 240, "<< Pag 2", 0, go_m2, s);
        return;
    }

    if (page == PAGE_TEMP) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_ORANGE, ALIGN_CENTER, "Temp C/F/K");
        lv_obj_t *c = mk_box(s->view, 6, 36, 244, 176, 22, C_CARD);
        s->l1 = mk_text(c, 0, 14, 244, FT_POINT, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 78, 244, FT_NAME,  C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 124, 244, FT_NAME, C_MUTED, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 224, 118, "-10", 0, temp_m10, s); mk_pill(s->view, 132, 224, 118, "+10", 0, temp_p10, s);
        mk_pill(s->view,   6, 282, 118, "-1",  0, temp_m1,  s); mk_pill(s->view, 132, 282, 118, "+1",  0, temp_p1,  s);
        mk_pill(s->view,   6, 340, 244, "Ler Batt", 0, temp_bat, s);
        update_temp(s); return;
    }
    if (page == PAGE_UNIT) {
        s->l4 = mk_text(s->view, 0, 6, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "");
        lv_obj_t *c = mk_box(s->view, 6, 36, 244, 176, 22, C_CARD);
        s->l1 = mk_text(c, 0, 18, 244, FT_GAMES, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 76, 244, FT_NAME,  C_GREEN, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 124, 244, FT_NAME, C_MUTED, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 224, 118, "-10", 0, unit_m10, s); mk_pill(s->view, 132, 224, 118, "+10", 0, unit_p10, s);
        mk_pill(s->view,   6, 282, 118, "-1",  0, unit_m1,  s); mk_pill(s->view, 132, 282, 118, "+1",  0, unit_p1,  s);
        mk_pill(s->view,   6, 340, 244, "Trocar", 0, unit_next, s);
        update_unit(s); return;
    }
    if (page == PAGE_LAB) {
        s->l4 = mk_text(s->view, 0, 6, 256, FT_SMALL, C_GREEN, ALIGN_CENTER, "");
        lv_obj_t *c = mk_box(s->view, 6, 36, 244, 176, 22, C_CARD);
        s->l1 = mk_text(c, 0, 18, 244, FT_GAMES, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 76, 244, FT_BTN,   C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 124, 244, FT_BTN,  C_SERVE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 224, 244, "Iniciar", &s->lt_toggle, lab_toggle, s);
        mk_pill(s->view,   6, 282, 118, "Zerar", 0, lab_reset,  s); mk_pill(s->view, 132, 282, 118, "Modo", 0, lab_switch, s);
        mk_text(s->view,   0, 352, 256, FT_SMALL, C_MUTED, ALIGN_CENTER, "Voltar: Menu");
        update_lab(s); return;
    }
    if (page == PAGE_SPEC) {
        s->l4 = mk_text(s->view, 0, 6, 256, FT_SMALL, C_PURPLE, ALIGN_CENTER, "");
        s->swatch = mk_box(s->view, 6, 38, 244, 108, 22, C_CYAN);
        lv_obj_t *c = mk_box(s->view, 6, 156, 244, 124, 22, C_CARD);
        s->l1 = mk_text(c, 0, 10, 244, FT_GAMES, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 52, 244, FT_BTN,   C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 86, 244, FT_BTN,   C_SERVE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 294, 118, "-20 nm", 0, spec_m20, s); mk_pill(s->view, 132, 294, 118, "+20 nm", 0, spec_p20, s);
        mk_text(s->view,   0, 356, 256, FT_SMALL, C_MUTED, ALIGN_CENTER, "400 - 700 nm");
        update_spec(s); return;
    }
    if (page == PAGE_CONS) {
        s->l4 = mk_text(s->view, 0, 6, 256, FT_SMALL, C_SERVE, ALIGN_CENTER, "");
        lv_obj_t *c = mk_box(s->view, 6, 38, 244, 174, 22, C_CARD);
        s->l1 = mk_text(c, 0, 18, 244, FT_BTN, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 72, 244, FT_BTN, C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 124, 244, FT_BTN, C_GREEN, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 224, 118, "-10", 0, ohm_m, s); mk_pill(s->view, 132, 224, 118, "+10", 0, ohm_p, s);
        mk_pill(s->view,   6, 282, 244, "V / ohm", 0, ohm_toggle, s);
        mk_pill(s->view,   6, 340, 244, "Proxima", 0, cons_next, s);
        update_cons(s); return;
    }
    if (page == PAGE_THUN) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_YELLOW, ALIGN_CENTER, "Trovao (Som)");
        lv_obj_t *c = mk_box(s->view, 6, 38, 244, 180, 22, C_CARD);
        s->l1 = mk_text(c, 0, 18, 244, FT_GAMES, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 74, 244, FT_POINT, C_YELLOW, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 136, 244, FT_SMALL, C_MUTED, ALIGN_CENTER, "");
        mk_pill(s->view, 6, 232, 244, "Raio!", &s->lt_toggle, thun_toggle, s);
        mk_pill(s->view, 6, 294, 244, "Zerar", 0, thun_reset, s);
        update_thun(s); return;
    }
    if (page == PAGE_PSIM) {
        s->psim_t0 = lv_tick_get();
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_GREEN, ALIGN_CENTER, "Pendulo Sim");
        lv_obj_t *arena = mk_box(s->view, 6, 36, 244, 146, 22, C_CARD);
        lv_obj_clear_flag(arena, FL_CLICKABLE);
        mk_box(arena, 86, 12, 72, 5, 2, C_LINE);
        mk_box(arena, 118, 14, 8, 8, 4, C_WHITE);
        for (int k = 0; k < 7; k++) {
            s->psim_str[k] = mk_box(arena, 120, 24 + k * 7, 5, 5, 2, C_MUTED);
            lv_obj_clear_flag(s->psim_str[k], FL_CLICKABLE);
        }
        s->psim_bob = mk_box(arena, 109, 78, 26, 26, 13, C_GREEN);
        lv_obj_clear_flag(s->psim_bob, FL_CLICKABLE);
        lv_obj_t *c = mk_box(s->view, 6, 192, 244, 134, 22, C_CARD);
        s->l1 = mk_text(c, 0, 12, 244, FT_BTN, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 52, 244, FT_BTN, C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 92, 244, FT_BTN, C_SERVE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 340, 118, "-0.25m", 0, psim_m, s); mk_pill(s->view, 132, 340, 118, "+0.25m", 0, psim_p, s);
        update_psim(s); animate_psim(s); return;
    }
    if (page == PAGE_RES) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_ORANGE, ALIGN_CENTER, "Resistor");
        lv_obj_t *body = mk_box(s->view, 18, 46, 220, 84, 26, 0xce59);
        s->res_sw[0] = mk_box(body, 34, 0, 26, 84, 0, C_BROWN);
        s->res_sw[1] = mk_box(body, 86, 0, 26, 84, 0, C_BLACK);
        s->res_sw[2] = mk_box(body, 138, 0, 26, 84, 0, C_RED);
        mk_box(body, 182, 0, 14, 84, 0, C_SERVE);
        lv_obj_t *c = mk_box(s->view, 6, 144, 244, 116, 22, C_CARD);
        s->l1 = mk_text(c, 0, 18, 244, FT_GAMES, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 72, 244, FT_BTN,   C_CYAN,  ALIGN_CENTER, "");
        mk_pill(s->view,   6, 274, 118, "-", 0, res_m, s); mk_pill(s->view, 132, 274, 118, "+", 0, res_p, s);
        mk_pill(s->view,   6, 336, 244, "Proxima faixa", 0, res_band, s);
        update_res(s); return;
    }
    if (page == PAGE_ENG) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "Energia E/P");
        lv_obj_t *c = mk_box(s->view, 6, 36, 244, 196, 22, C_CARD);
        s->l1 = mk_text(c, 0, 16, 244, FT_SMALL, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 56, 244, FT_BTN, C_MUTED, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 108, 244, FT_BTN, C_GREEN, ALIGN_CENTER, "");
        s->l4 = mk_text(c, 0, 150, 244, FT_BTN, C_ORANGE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 248, 118, "-", 0, eng_m, s); mk_pill(s->view, 132, 248, 118, "+", 0, eng_p, s);
        mk_pill(s->view,   6, 314, 244, "Trocar m/v/h", 0, eng_next, s);
        update_eng(s); return;
    }
    if (page == PAGE_PLAN) {
        s->l4 = mk_text(s->view, 0, 6, 256, FT_SMALL, C_PURPLE, ALIGN_CENTER, "");
        lv_obj_t *c = mk_box(s->view, 6, 38, 244, 180, 22, C_CARD);
        s->l1 = mk_text(c, 0, 16, 244, FT_BTN,   C_CYAN,  ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 64, 244, FT_BTN,   C_MUTED, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 116, 244, FT_GAMES, C_SERVE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 236, 118, "-5 kg", 0, plan_m, s); mk_pill(s->view, 132, 236, 118, "+5 kg", 0, plan_p, s);
        mk_pill(s->view,   6, 304, 244, "Planeta", 0, plan_next, s);
        update_plan(s); return;
    }
    if (page == PAGE_DOPP) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_RED, ALIGN_CENTER, "Doppler");
        lv_obj_t *c = mk_box(s->view, 6, 36, 244, 196, 22, C_CARD);
        s->l1 = mk_text(c, 0, 14, 244, FT_BTN, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 56, 244, FT_BTN, C_MUTED, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 108, 244, FT_BTN, C_GREEN, ALIGN_CENTER, "");
        s->l4 = mk_text(c, 0, 150, 244, FT_BTN, C_ORANGE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 248, 118, "-", 0, dopp_m, s); mk_pill(s->view, 132, 248, 118, "+", 0, dopp_p, s);
        mk_pill(s->view,   6, 314, 244, "Trocar f / v", 0, dopp_next, s);
        update_dopp(s); return;
    }
    if (page == PAGE_PROJ) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_GREEN, ALIGN_CENTER, "Lanc. Obliq");
        lv_obj_t *arena = mk_box(s->view, 6, 36, 244, 92, 20, C_CARD);
        for (int i = 0; i < 7; i++) s->proj_dots[i] = mk_box(arena, 14 + i * 34, 60, 8, 8, 4, C_GREEN);
        lv_obj_t *c = mk_box(s->view, 6, 138, 244, 126, 22, C_CARD);
        s->l1 = mk_text(c, 0, 10, 244, FT_BTN, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 48, 244, FT_BTN, C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 84, 244, FT_BTN, C_SERVE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 276, 118, "-5 m/s", 0, proj_m, s); mk_pill(s->view, 132, 276, 118, "+5 m/s", 0, proj_p, s);
        mk_pill(s->view,   6, 336, 244, "Angulo", 0, proj_ang, s);
        update_proj(s); return;
    }
    if (page == PAGE_CAL) {
        s->l4 = mk_text(s->view, 0, 6, 256, FT_SMALL, C_ORANGE, ALIGN_CENTER, "");
        lv_obj_t *c = mk_box(s->view, 6, 36, 244, 162, 22, C_CARD);
        s->l1 = mk_text(c, 0, 14, 244, FT_BTN, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 58, 244, FT_BTN, C_CYAN,  ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 108, 244, FT_GAMES, C_SERVE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 212, 118, "-", 0, cal_m, s); mk_pill(s->view, 132, 212, 118, "+", 0, cal_p, s);
        mk_pill(s->view,   6, 272, 244, "Trocar m/dT", 0, cal_sel_next, s);
        mk_pill(s->view,   6, 334, 244, "Material", 0, cal_mat_next, s);
        update_cal(s); return;
    }
    if (page == PAGE_OPT) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_PURPLE, ALIGN_CENTER, "Optica Gauss");
        lv_obj_t *c = mk_box(s->view, 6, 36, 244, 196, 22, C_CARD);
        s->l1 = mk_text(c, 0, 14, 244, FT_BTN, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 56, 244, FT_BTN, C_MUTED, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 106, 244, FT_BTN, C_CYAN,  ALIGN_CENTER, "");
        s->l4 = mk_text(c, 0, 150, 244, FT_BTN, C_SERVE, ALIGN_CENTER, "");
        mk_pill(s->view,   6, 248, 118, "-2", 0, opt_m, s); mk_pill(s->view, 132, 248, 118, "+2", 0, opt_p, s);
        mk_pill(s->view,   6, 314, 244, "Trocar f / p", 0, opt_next, s);
        update_opt(s); return;
    }
    if (page == PAGE_GAS) {
        mk_text(s->view, 0, 6, 256, FT_SMALL, C_CYAN, ALIGN_CENTER, "Gases PV=nRT");
        lv_obj_t *c = mk_box(s->view, 6, 36, 244, 196, 22, C_CARD);
        s->l1 = mk_text(c, 0, 14, 244, FT_BTN, C_WHITE, ALIGN_CENTER, "");
        s->l2 = mk_text(c, 0, 58, 244, FT_SMALL, C_MUTED, ALIGN_CENTER, "");
        s->l3 = mk_text(c, 0, 106, 244, FT_BTN, C_GREEN, ALIGN_CENTER, "");
        s->l4 = mk_text(c, 0, 150, 244, FT_BTN, C_CYAN,  ALIGN_CENTER, "");
        mk_pill(s->view,   6, 248, 118, "-", 0, gas_m, s); mk_pill(s->view, 132, 248, 118, "+", 0, gas_p, s);
        mk_pill(s->view,   6, 314, 244, "Trocar n/V/T", 0, gas_next, s);
        update_gas(s); return;
    }
    /* PAGE_REQ */
    mk_text(s->view, 0, 6, 256, FT_SMALL, C_SERVE, ALIGN_CENTER, "Serie/Paral.");
    lv_obj_t *c = mk_box(s->view, 6, 36, 244, 196, 22, C_CARD);
    s->l1 = mk_text(c, 0, 14, 244, FT_BTN, C_WHITE, ALIGN_CENTER, "");
    s->l2 = mk_text(c, 0, 56, 244, FT_BTN, C_MUTED, ALIGN_CENTER, "");
    s->l3 = mk_text(c, 0, 106, 244, FT_BTN, C_ORANGE, ALIGN_CENTER, "");
    s->l4 = mk_text(c, 0, 150, 244, FT_BTN, C_CYAN,   ALIGN_CENTER, "");
    mk_pill(s->view,   6, 248, 118, "-50", 0, req_m, s); mk_pill(s->view, 132, 248, 118, "+50", 0, req_p, s);
    mk_pill(s->view,   6, 314, 244, "Trocar R1/R2", 0, req_next, s);
    update_req(s);
}

static void fisica_tick(lv_timer_t *t) {
    Fisica *s = (Fisica *)timer_user_data(t);
    if (s->next_page != PAGE_NONE) { build_page(s, s->next_page); return; }
    if (s->page == PAGE_LAB && s->lab_mode == 0 && s->lab_run) update_lab(s);
    else if (s->page == PAGE_THUN && s->thun_run) update_thun(s);
    else if (s->page == PAGE_PSIM) animate_psim(s);
}

static void *fisica_create(lv_obj_t *root) {
    Fisica *s = (Fisica *)app_malloc(sizeof(Fisica));
    if (!s) return 0;
    fill8(s, 0, sizeof(Fisica));
    s->view = mk_root(root);
    lv_obj_clear_flag(s->view, FL_CLICKABLE);
    s->next_page = PAGE_NONE;
    s->temp_c_x10 = 250; s->unit_val = 100; s->spec_nm = 530;
    s->ohm_v_x10 = 120; s->ohm_r = 100;
    s->psim_idx = 3;
    s->res_b1 = 1; s->res_b2 = 0; s->res_mul = 2;
    s->eng_m = 2; s->eng_v = 5; s->eng_h = 3;
    s->plan_idx = 3; s->plan_mass = 70;
    s->dopp_f = 440; s->dopp_v = 30;
    s->proj_ang_idx = 2; s->proj_v0 = 20;
    s->cal_mat = 0; s->cal_m = 500; s->cal_dt = 20;
    s->opt_f = 10; s->opt_p = 25;
    s->gas_n_x10 = 10; s->gas_v = 22; s->gas_t = 300;
    s->req_r1 = 100; s->req_r2 = 200;

    build_page(s, PAGE_MENU1);
    s->timer = lv_timer_create(fisica_tick, 40, s);
    return s;
}

static int fisica_back(void *st) {
    Fisica *s = (Fisica *)st;
    if (s->page > PAGE_MENU3) { request_page(s, s->last_menu); return 1; }
    return 0;
}

static void fisica_destroy(void *st) {
    Fisica *s = (Fisica *)st;
    if (s->timer) { lv_timer_del(s->timer); s->timer = 0; }
    app_free(s);
}

APP_EXPORT(fisica_hub, "FisicaHub", 0, fisica_create, fisica_back, fisica_destroy)
