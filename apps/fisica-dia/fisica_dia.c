/* SPDX-License-Identifier: Apache-2.0 */
/* fisica_dia.c: "Física no Dia a Dia" (.f3x) — 40 Everyday Phenomena Explained
 * across Fisica 1, 2, 3, 4 & Moderna, with key formulas/principles.
 * for Samsung Galaxy Fit3 (SM-R390, R390XXU0AZA3, fit3-toolkit).
 */
#include "ui.h"
#include "font_pt18.h"

#define C_PANEL 0x1903
#define C_F1    0x46ea
#define C_F2    0x4d9f
#define C_F3    0xfde4
#define C_F4    0xb39f
#define C_FM    0xfb56

#include "fisica_dia_assets.h"
#include "fisica_dia_data.h"

enum {
    LVL_HOME   = 0,
    LVL_LIST   = 1,
    LVL_DETAIL = 2
};

typedef struct {
    u8 level, dirty_ui;
    u8 branch_idx; /* 0..4 */
    u8 list_page;  /* 0..1 (4 items per page) */
    u8 item_idx;   /* 0..39 */

    lv_obj_t *view;
    lv_timer_t *timer;
    lv_obj_t *row_btns[5];
} DiaState;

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

static lv_obj_t *mk_pt_pill(lv_obj_t *parent, i32 x, i32 y, i32 w, const char *text, void (*cb)(lv_event_t *), void *ud) {
    lv_obj_t *b = mk_box(parent, x, y, w, 50, 100, C_BTN);
    mk_text(b, 0, 13, w, &FONT_PT18, C_WHITE, ALIGN_CENTER, text);
    lv_obj_add_event_cb(b, cb, 0, ud);
    return b;
}

static void on_branch_tap(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    DiaState *s = (DiaState *)lv_event_get_user_data(e);
    lv_obj_t *t = lv_event_get_target(e);
    for (u8 i = 0; i < N_BRANCHES; i++) {
        if (s->row_btns[i] == t) {
            motor_once(1, 1);
            s->branch_idx = i;
            s->list_page = 0;
            s->level = LVL_LIST;
            s->dirty_ui = 1;
            return;
        }
    }
}

static void on_item_tap(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    DiaState *s = (DiaState *)lv_event_get_user_data(e);
    lv_obj_t *t = lv_event_get_target(e);
    const BranchRec *br = &BRANCHES[s->branch_idx];
    u8 base = (u8)(br->start + s->list_page * 4u);
    for (u8 k = 0; k < 4; k++) {
        if (s->row_btns[k] == t && base + k < br->start + br->count) {
            motor_once(1, 1);
            s->item_idx = (u8)(base + k);
            s->level = LVL_DETAIL;
            s->dirty_ui = 1;
            return;
        }
    }
}

static void on_prev_pg(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    DiaState *s = (DiaState *)lv_event_get_user_data(e);
    if (s->list_page > 0) { motor_once(1, 1); s->list_page--; s->dirty_ui = 1; }
}

static void on_next_pg(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    DiaState *s = (DiaState *)lv_event_get_user_data(e);
    const BranchRec *br = &BRANCHES[s->branch_idx];
    u8 pages = (u8)((br->count + 3u) / 4u);
    if (s->list_page + 1u < pages) { motor_once(1, 1); s->list_page++; s->dirty_ui = 1; }
}

static void on_back_list(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    DiaState *s = (DiaState *)lv_event_get_user_data(e);
    motor_once(1, 1); s->level = LVL_LIST; s->dirty_ui = 1;
}

static void build_ui(DiaState *s) {
    char b1[64], b2[64], exp[250], *p;
    s->dirty_ui = 0;
    for (int i = 0; i < 5; i++) s->row_btns[i] = 0;
    lv_obj_clean(s->view);

    /* ---- LEVEL 0: 5 Physics Branches ---- */
    if (s->level == LVL_HOME) {
        mk_text(s->view, 0, 5, 256, &FONT_PT18, C_F3, ALIGN_CENTER, "Física no Dia a Dia");

        for (u8 i = 0; i < N_BRANCHES; i++) {
            const BranchRec *br = &BRANCHES[i];
            i32 y = 34 + (i32)i * 73;
            lv_obj_t *card = mk_box(s->view, 6, y, 244, 67, 18, C_CARD);
            mk_decor(card, 0, 14, 5, 39, 2, br->color);

            lv_obj_t *im = lv_img_create(card);
            lv_img_set_src(im, branch_icon(i));
            lv_obj_set_pos(im, 12, 19);

            bpe_unpack(br->title_off, b1, sizeof(b1));
            bpe_unpack(br->sub_off,   b2, sizeof(b2));
            mk_text(card, 50,  8, 152, &FONT_PT18, C_WHITE,   ALIGN_LEFT, b1);
            mk_text(card, 50, 36, 152, &FONT_PT18, br->color, ALIGN_LEFT, b2);

            putn(b1, br->count, 1);
            mk_text(card, 204, 21, 34, &FONT_PT18, C_MUTED, ALIGN_CENTER, b1);

            lv_obj_add_event_cb(card, on_branch_tap, 0, s);
            s->row_btns[i] = card;
        }
        return;
    }

    /* ---- LEVEL 1: Questions List (4 per page) ---- */
    if (s->level == LVL_LIST) {
        const BranchRec *br = &BRANCHES[s->branch_idx];
        u8 pages = (u8)((br->count + 3u) / 4u);
        if (s->list_page >= pages) s->list_page = 0;

        bpe_unpack(br->title_off, b1, sizeof(b1));
        p = put(exp, b1); p = put(p, " (");
        p = putn(p, (u32)s->list_page + 1u, 1); *p++ = '/';
        p = putn(p, pages, 1); put(p, ")");
        mk_text(s->view, 0, 5, 256, &FONT_PT18, br->color, ALIGN_CENTER, exp);

        u8 base = (u8)(br->start + s->list_page * 4u);
        for (u8 k = 0; k < 4; k++) {
            u8 idx = (u8)(base + k);
            if (idx >= br->start + br->count) break;
            const ItemRec *it = &ITEMS[idx];

            lv_obj_t *card = mk_box(s->view, 6, 34 + (i32)k * 76, 244, 68, 16, C_CARD);
            mk_decor(card, 10, 18, 6, 32, 3, br->color);
            bpe_unpack(it->q_off, b1, sizeof(b1));
            mk_text(card, 24, 22, 210, &FONT_PT18, C_WHITE, ALIGN_LEFT, b1);

            lv_obj_add_event_cb(card, on_item_tap, 0, s);
            s->row_btns[k] = card;
        }

        lv_obj_t *bp = mk_pt_pill(s->view,   6, 342, 118, "< Ant",  on_prev_pg, s);
        lv_obj_t *bn = mk_pt_pill(s->view, 132, 342, 118, "Próx >", on_next_pg, s);
        if (s->list_page == 0)         set_bg_color(bp, C_BTN_OFF);
        if (s->list_page + 1 >= pages) set_bg_color(bn, C_BTN_OFF);
        return;
    }

    /* ---- LEVEL 2: Explanation + Key Formula ---- */
    const BranchRec *br = &BRANCHES[s->branch_idx];
    const ItemRec   *it = &ITEMS[s->item_idx < N_ITEMS ? s->item_idx : 0];

    bpe_unpack(it->q_off, b1, sizeof(b1));
    mk_text(s->view, 4, 5, 248, &FONT_PT18, br->color, ALIGN_CENTER, b1);

    /* Explanation card */
    lv_obj_t *ec = mk_decor(s->view, 6, 34, 244, 240, 18, C_CARD);
    mk_decor(ec, 20, 0, 204, 3, 1, br->color);
    bpe_unpack(it->exp_off, exp, sizeof(exp));
    mk_text(ec, 14, 12, 216, &FONT_PT18, C_WHITE, ALIGN_LEFT, exp);

    /* Key principle / formula pill */
    lv_obj_t *lc = mk_decor(s->view, 6, 282, 244, 52, 16, C_PANEL);
    bpe_unpack(it->law_off, b2, sizeof(b2));
    mk_text(lc, 6, 14, 232, &FONT_PT18, br->color, ALIGN_CENTER, b2);

    mk_pt_pill(s->view, 6, 342, 244, "< Voltar", on_back_list, s);
}

static void dia_tick(lv_timer_t *t) {
    DiaState *s = (DiaState *)timer_user_data(t);
    if (s->dirty_ui) build_ui(s);
}

static void *dia_create(lv_obj_t *root) {
    DiaState *s = (DiaState *)app_malloc(sizeof(DiaState));
    if (!s) return 0;
    fill8(s, 0, sizeof(DiaState));
    s->view = mk_root(root);
    lv_obj_clear_flag(s->view, FL_CLICKABLE);
    s->level = LVL_HOME;
    build_ui(s);
    s->timer = lv_timer_create(dia_tick, 30, s);
    return s;
}

static int dia_back(void *st) {
    DiaState *s = (DiaState *)st;
    if (s->level == LVL_DETAIL) { s->level = LVL_LIST; s->dirty_ui = 1; return 1; }
    if (s->level == LVL_LIST)   { s->level = LVL_HOME; s->dirty_ui = 1; return 1; }
    return 0;
}

static void dia_destroy(void *st) {
    DiaState *s = (DiaState *)st;
    if (s->timer) { lv_timer_del(s->timer); s->timer = 0; }
    app_free(s);
}

APP_EXPORT(fisica_dia, "FisicaDia", 0, dia_create, dia_back, dia_destroy)
