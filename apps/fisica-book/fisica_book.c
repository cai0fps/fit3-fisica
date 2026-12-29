/* SPDX-License-Identifier: Apache-2.0 */
/* fisica_book.c v2: Complete Offline Physics Formula Book & Application Guide (.f3x)
 * 5 Branches (Fisica 1, 2, 3, 4 & Moderna) -> 28 Subtopics -> 198 Textbook Formulas + Summaries.
 * for Samsung Galaxy Fit3 (SM-R390, R390XXU0AZA3, fit3-toolkit).
 *
 * Features:
 *   - Embedded Apache-2.0 Roboto-Medium math & PT-BR fonts (FONT_EQ20, FONT_DESC16):
 *     real superscripts (² ³ ⁴), subscripts (₀ ₁ ₂), Greek letters (Δ π λ ω θ ρ μ ε γ σ Φ τ),
 *     math symbols (√ · ± ≥ °) and full Portuguese accents.
 *   - Tap ANY formula card to open its practical Summary & Application screen!
 *   - Lossless BPE string compression (zero recursion, bounded stack & output buffer).
 *   - Deferred UI rebuild via 30 ms timer (zero LVGL use-after-free).
 */
#include "ui.h"
#include "font_pt18.h"
#define FONT_EQ20   FONT_PT18
#define FONT_DESC16 FONT_PT18

#define C_PANEL 0x1903
#define C_F1    0x46ea /* emerald green - Mecanica */
#define C_F2    0x4d9f /* sky cyan      - Termo/Ondas */
#define C_F3    0xfde4 /* electric gold - Eletromagnetismo */
#define C_F4    0xb39f /* violet prism  - Optica & EM */
#define C_FM    0xfb56 /* quantum pink  - Fisica Moderna */

#include "fisica_book_assets.h"
#include "fisica_book_data.h"

enum {
    LVL_HOME     = 0,
    LVL_TOPICS   = 1,
    LVL_FORMULAS = 2,
    LVL_DETAIL   = 3
};

typedef struct {
    u8 level;
    u8 dirty_ui;
    u8 branch_idx;  /* 0..4 */
    u8 topic_idx;   /* 0..27 */
    u8 f_page;      /* 0..(n_pages-1) */
    u16 sel_f_idx;  /* 0..197 selected formula for LVL_DETAIL */

    lv_obj_t *view;
    lv_timer_t *timer;
    lv_obj_t *row_btns[6];
} BookState;

/* Bounded, non-recursive BPE decoder into dst[0..cap-1] */
static char *bpe_unpack(u16 off, char *dst, u32 cap) {
    u8 stk[96];
    u32 out_i = 0;
    const u8 *src = BPE_POOL + off;
    while (*src && out_i + 1u < cap) {
        u32 sp = 0;
        stk[sp++] = *src++;
        while (sp > 0 && out_i + 1u < cap) {
            u8 c = stk[--sp];
            u8 l = BPE_L[c];
            if (l == 0) {
                dst[out_i++] = (char)c;
            } else if (sp + 2u <= sizeof(stk)) {
                stk[sp++] = BPE_R[c];
                stk[sp++] = l;
            }
        }
    }
    dst[out_i] = 0;
    return dst;
}

static const Icon *branch_icon(u8 idx) {
    switch (idx) {
        case 0: return &ICO_F1;
        case 1: return &ICO_F2;
        case 2: return &ICO_F3;
        case 3: return &ICO_F4;
        default: return &ICO_FM;
    }
}

static lv_obj_t *mk_decor(lv_obj_t *parent, i32 x, i32 y, i32 w, i32 h, i32 r, u16 c) {
    lv_obj_t *o = mk_box(parent, x, y, w, h, r, c);
    lv_obj_clear_flag(o, FL_CLICKABLE);
    return o;
}

/* Custom pill button using our UTF-8 font so accents ("Próx >", "Tópicos") render cleanly */
static lv_obj_t *mk_pt_pill(lv_obj_t *parent, i32 x, i32 y, i32 w, const char *text, void (*cb)(lv_event_t *), void *ud) {
    lv_obj_t *b = mk_box(parent, x, y, w, 50, 100, C_BTN);
    mk_text(b, 0, 14, w, &FONT_DESC16, C_WHITE, ALIGN_CENTER, text);
    lv_obj_add_event_cb(b, cb, 0, ud);
    return b;
}

/* ---- event callbacks (all defer rebuild to timer -> zero UAF) ---- */
static void on_branch_tap(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    lv_obj_t *t = lv_event_get_target(e);
    for (u8 i = 0; i < N_BRANCHES; i++) {
        if (s->row_btns[i] == t) {
            motor_once(1, 1);
            s->branch_idx = i;
            s->level = LVL_TOPICS;
            s->dirty_ui = 1;
            return;
        }
    }
}

static void on_topic_tap(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    lv_obj_t *t = lv_event_get_target(e);
    const BranchRec *br = &BRANCHES[s->branch_idx];
    for (u8 i = 0; i < br->t_count && i < 6; i++) {
        if (s->row_btns[i] == t) {
            motor_once(1, 1);
            s->topic_idx = (u8)(br->t_start + i);
            s->f_page = 0;
            s->level = LVL_FORMULAS;
            s->dirty_ui = 1;
            return;
        }
    }
}

static void on_formula_tap(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    lv_obj_t *t = lv_event_get_target(e);
    const TopicRec *tp = &TOPICS[s->topic_idx];
    u16 base = (u16)(tp->f_start + (u16)s->f_page * 3u);
    for (u8 k = 0; k < 3; k++) {
        if (s->row_btns[k] == t && base + k < tp->f_start + tp->f_count) {
            motor_once(1, 1);
            s->sel_f_idx = (u16)(base + k);
            s->level = LVL_DETAIL;
            s->dirty_ui = 1;
            return;
        }
    }
}

static void on_prev_page(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    if (s->f_page > 0) { motor_once(1, 1); s->f_page--; s->dirty_ui = 1; }
}

static void on_next_page(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    const TopicRec *tp = &TOPICS[s->topic_idx];
    u8 pages = (u8)((tp->f_count + 2u) / 3u);
    if (s->f_page + 1u < pages) { motor_once(1, 1); s->f_page++; s->dirty_ui = 1; }
}

static void on_back_topics(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    motor_once(1, 1); s->level = LVL_TOPICS; s->dirty_ui = 1;
}

static void on_back_formulas(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    motor_once(1, 1); s->level = LVL_FORMULAS; s->dirty_ui = 1;
}

static void build_ui(BookState *s) {
    char buf1[64], buf2[64], desc[240], *p;
    s->dirty_ui = 0;
    for (int i = 0; i < 6; i++) s->row_btns[i] = 0;
    lv_obj_clean(s->view);

    /* ---- LEVEL 0: 5 Physics Branches ---- */
    if (s->level == LVL_HOME) {
        mk_text(s->view, 0, 5, 256, &FONT_DESC16, C_F2, ALIGN_CENTER, "Formulário Física");

        for (u8 i = 0; i < N_BRANCHES; i++) {
            const BranchRec *br = &BRANCHES[i];
            i32 y = 34 + (i32)i * 73;
            lv_obj_t *card = mk_box(s->view, 6, y, 244, 67, 18, C_CARD);
            mk_decor(card, 0, 14, 5, 39, 2, br->color);

            lv_obj_t *im = lv_img_create(card);
            lv_img_set_src(im, branch_icon(i));
            lv_obj_set_pos(im, 12, 19);

            bpe_unpack(br->title_off, buf1, sizeof(buf1));
            bpe_unpack(br->sub_off,   buf2, sizeof(buf2));
            mk_text(card, 50, 10, 146, &FONT_DESC16, C_WHITE,   ALIGN_LEFT, buf1);
            mk_text(card, 50, 36, 152, &FONT_DESC16, br->color, ALIGN_LEFT, buf2);

            p = putn(buf1, br->t_count, 1); put(p, "t");
            mk_text(card, 202, 22, 36, &FONT_DESC16, C_MUTED, ALIGN_CENTER, buf1);

            lv_obj_add_event_cb(card, on_branch_tap, 0, s);
            s->row_btns[i] = card;
        }
        return;
    }

    /* ---- LEVEL 1: Subtopics of Selected Branch ---- */
    if (s->level == LVL_TOPICS) {
        const BranchRec *br = &BRANCHES[s->branch_idx];
        bpe_unpack(br->title_off, buf1, sizeof(buf1));
        bpe_unpack(br->sub_off,   buf2, sizeof(buf2));
        p = put(desc, buf1); p = put(p, " · "); put(p, buf2);
        mk_text(s->view, 0, 5, 256, &FONT_DESC16, br->color, ALIGN_CENTER, desc);

        u8 cnt = br->t_count;
        i32 row_h  = (cnt <= 5) ? 62 : 54;
        i32 step_y = (cnt <= 5) ? 69 : 60;
        i32 top_y  = (cnt <= 5) ? 38 : 34;

        for (u8 i = 0; i < cnt && i < 6; i++) {
            const TopicRec *tp = &TOPICS[br->t_start + i];
            lv_obj_t *card = mk_box(s->view, 6, top_y + (i32)i * step_y, 244, row_h, 16, C_CARD);
            mk_decor(card, 10, (row_h - 24) / 2, 6, 24, 3, br->color);

            bpe_unpack(tp->name_off, buf1, sizeof(buf1));
            mk_text(card, 24, (row_h - 22) / 2, 180, &FONT_DESC16, C_WHITE, ALIGN_LEFT, buf1);

            putn(buf2, tp->f_count, 1);
            mk_text(card, 204, (row_h - 21) / 2, 32, &FONT_DESC16, br->color, ALIGN_CENTER, buf2);

            lv_obj_add_event_cb(card, on_topic_tap, 0, s);
            s->row_btns[i] = card;
        }
        return;
    }

    /* ---- LEVEL 2: Formula Cards (tap any card to view Summary!) ---- */
    if (s->level == LVL_FORMULAS) {
        const BranchRec *br = &BRANCHES[s->branch_idx];
        const TopicRec  *tp = &TOPICS[s->topic_idx];
        u8 pages = (u8)((tp->f_count + 2u) / 3u);
        if (s->f_page >= pages) s->f_page = 0;

        bpe_unpack(tp->name_off, buf1, sizeof(buf1));
        p = put(desc, buf1); p = put(p, " (");
        p = putn(p, (u32)s->f_page + 1u, 1); *p++ = '/';
        p = putn(p, pages, 1); put(p, ")");
        mk_text(s->view, 0, 5, 256, &FONT_DESC16, br->color, ALIGN_CENTER, desc);

        u16 base = (u16)(tp->f_start + (u16)s->f_page * 3u);
        for (u8 k = 0; k < 3; k++) {
            u16 idx = (u16)(base + k);
            if (idx >= tp->f_start + tp->f_count) break;
            const FormulaRec *fr = &FORMULAS[idx];

            lv_obj_t *fc = mk_box(s->view, 6, 33 + (i32)k * 100, 244, 93, 18, C_CARD);
            mk_decor(fc, 20, 0, 204, 3, 1, br->color);

            bpe_unpack(fr->name_off, buf1, sizeof(buf1));
            bpe_unpack(fr->eq_off,   buf2, sizeof(buf2));
            mk_text(fc, 6, 9, 232, &FONT_DESC16, br->color, ALIGN_CENTER, buf1);

            const void *eq_font = fr->small_eq ? (const void *)&FONT_DESC16 : (const void *)&FONT_EQ20;
            i32 eq_y = fr->small_eq ? 46 : 42;
            mk_text(fc, 4, eq_y, 236, eq_font, C_WHITE, ALIGN_CENTER, buf2);

            lv_obj_add_event_cb(fc, on_formula_tap, 0, s);
            s->row_btns[k] = fc;
        }

        if (pages > 1) {
            lv_obj_t *b_prev = mk_pt_pill(s->view,   6, 342, 118, "< Ant",  on_prev_page, s);
            lv_obj_t *b_next = mk_pt_pill(s->view, 132, 342, 118, "Próx >", on_next_page, s);
            if (s->f_page == 0)         set_bg_color(b_prev, C_BTN_OFF);
            if (s->f_page + 1 >= pages) set_bg_color(b_next, C_BTN_OFF);
        } else {
            mk_pt_pill(s->view, 6, 342, 244, "< Tópicos", on_back_topics, s);
        }
        return;
    }

    /* ---- LEVEL 3: Formula Detail / Application Summary ---- */
    const BranchRec  *br = &BRANCHES[s->branch_idx];
    const FormulaRec *fr = &FORMULAS[s->sel_f_idx < N_FORMULAS ? s->sel_f_idx : 0];

    bpe_unpack(fr->name_off, buf1, sizeof(buf1));
    mk_text(s->view, 4, 5, 248, &FONT_DESC16, br->color, ALIGN_CENTER, buf1);

    /* Highlighted equation banner */
    lv_obj_t *eq_box = mk_decor(s->view, 6, 32, 244, 56, 16, C_PANEL);
    mk_decor(eq_box, 20, 0, 204, 3, 1, br->color);
    bpe_unpack(fr->eq_off, buf2, sizeof(buf2));
    const void *eq_font = fr->small_eq ? (const void *)&FONT_DESC16 : (const void *)&FONT_EQ20;
    mk_text(eq_box, 4, fr->small_eq ? 17 : 14, 236, eq_font, C_WHITE, ALIGN_CENTER, buf2);

    /* Practical application summary card (auto multi-line wrap in 216 px) */
    lv_obj_t *sc = mk_decor(s->view, 6, 96, 244, 236, 18, C_CARD);
    bpe_unpack(fr->desc_off, desc, sizeof(desc));
    mk_text(sc, 14, 12, 216, &FONT_DESC16, C_WHITE, ALIGN_LEFT, desc);

    mk_pt_pill(s->view, 6, 342, 244, "< Voltar", on_back_formulas, s);
}

static void book_tick(lv_timer_t *t) {
    BookState *s = (BookState *)timer_user_data(t);
    if (s->dirty_ui) build_ui(s);
}

static void *book_create(lv_obj_t *root) {
    BookState *s = (BookState *)app_malloc(sizeof(BookState));
    if (!s) return 0;
    fill8(s, 0, sizeof(BookState));
    s->view = mk_root(root);
    lv_obj_clear_flag(s->view, FL_CLICKABLE);
    s->level = LVL_HOME;
    build_ui(s);
    s->timer = lv_timer_create(book_tick, 30, s);
    return s;
}

static int book_back(void *st) {
    BookState *s = (BookState *)st;
    if (s->level == LVL_DETAIL) {
        s->level = LVL_FORMULAS;
        s->dirty_ui = 1;
        return 1;
    }
    if (s->level == LVL_FORMULAS) {
        s->level = LVL_TOPICS;
        s->dirty_ui = 1;
        return 1;
    }
    if (s->level == LVL_TOPICS) {
        s->level = LVL_HOME;
        s->dirty_ui = 1;
        return 1;
    }
    return 0;
}

static void book_destroy(void *st) {
    BookState *s = (BookState *)st;
    if (s->timer) { lv_timer_del(s->timer); s->timer = 0; }
    app_free(s);
}

APP_EXPORT(fisica_book, "FisicaBook", 0, book_create, book_back, book_destroy)
