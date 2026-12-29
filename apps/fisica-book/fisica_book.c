/* SPDX-License-Identifier: Apache-2.0 */
/* fisica_book.c: Complete Offline Physics Formula Book (.f3x)
 * 5 Branches (Fisica 1, 2, 3, 4 & Moderna) -> 28 Subtopics -> 198 Formulas.
 * for Samsung Galaxy Fit3 (SM-R390, R390XXU0AZA3, fit3-toolkit).
 *
 * Audited:
 *   - Zero globals (.data/.bss = 0), zero libc/libgcc
 *   - Zero-relocation flat string pool (u16 offsets)
 *   - Deferred UI rebuild via 30 ms timer (no lv_obj_clean inside EV_CLICKED)
 *   - Auto-font sizing (FT_BTN <= 14 chars, FT_SMALL 15..20 chars) -> zero wrapping
 */
#include "ui.h"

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
    LVL_FORMULAS = 2
};

typedef struct {
    u8 level;
    u8 dirty_ui;
    u8 branch_idx;  /* 0..4 */
    u8 topic_idx;   /* 0..27 */
    u8 f_page;      /* 0..(n_pages-1), 3 formulas per page */

    lv_obj_t *view;
    lv_timer_t *timer;
    lv_obj_t *row_btns[6];
} BookState;

static const char *S(u16 off) { return STR_POOL + off; }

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

static void on_prev_page(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    if (s->f_page > 0) {
        motor_once(1, 1);
        s->f_page--;
        s->dirty_ui = 1;
    }
}

static void on_next_page(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    const TopicRec *tp = &TOPICS[s->topic_idx];
    u8 pages = (u8)((tp->f_count + 2u) / 3u);
    if (s->f_page + 1u < pages) {
        motor_once(1, 1);
        s->f_page++;
        s->dirty_ui = 1;
    }
}

static void on_back_topics(lv_event_t *e) {
    if (lv_event_get_code(e) != EV_CLICKED) return;
    BookState *s = (BookState *)lv_event_get_user_data(e);
    motor_once(1, 1);
    s->level = LVL_TOPICS;
    s->dirty_ui = 1;
}

static void build_ui(BookState *s) {
    char hdr[TXT_MAX], *p;
    s->dirty_ui = 0;
    for (int i = 0; i < 6; i++) s->row_btns[i] = 0;
    lv_obj_clean(s->view);

    /* ---- LEVEL 0: 5 Physics Branches ---- */
    if (s->level == LVL_HOME) {
        mk_text(s->view, 0, 4, 256, FT_SMALL, C_F2, ALIGN_CENTER, "Formulario Fisica");

        for (u8 i = 0; i < N_BRANCHES; i++) {
            const BranchRec *br = &BRANCHES[i];
            i32 y = 34 + (i32)i * 73;
            lv_obj_t *card = mk_box(s->view, 6, y, 244, 67, 18, C_CARD);
            mk_decor(card, 0, 14, 5, 39, 2, br->color);

            lv_obj_t *im = lv_img_create(card);
            lv_img_set_src(im, branch_icon(i));
            lv_obj_set_pos(im, 12, 15);

            mk_text(card, 56,  7, 140, FT_BTN,   C_WHITE,   ALIGN_LEFT, S(br->title_off));
            mk_text(card, 56, 38, 148, FT_SMALL, br->color, ALIGN_LEFT, S(br->sub_off));

            /* Topic count badge on right */
            p = putn(hdr, br->t_count, 1); put(p, "t");
            mk_text(card, 198, 22, 38, FT_SMALL, C_MUTED, ALIGN_CENTER, hdr);

            lv_obj_add_event_cb(card, on_branch_tap, 0, s);
            s->row_btns[i] = card;
        }
        return;
    }

    /* ---- LEVEL 1: Subtopics of Selected Branch ---- */
    if (s->level == LVL_TOPICS) {
        const BranchRec *br = &BRANCHES[s->branch_idx];
        p = put(hdr, S(br->title_off)); p = put(p, ": "); put(p, S(br->sub_off));
        mk_text(s->view, 0, 4, 256, FT_SMALL, br->color, ALIGN_CENTER, hdr);

        u8 cnt = br->t_count;
        i32 row_h  = (cnt <= 5) ? 62 : 54;
        i32 step_y = (cnt <= 5) ? 69 : 60;
        i32 top_y  = (cnt <= 5) ? 38 : 34;

        for (u8 i = 0; i < cnt && i < 6; i++) {
            const TopicRec *tp = &TOPICS[br->t_start + i];
            lv_obj_t *card = mk_box(s->view, 6, top_y + (i32)i * step_y, 244, row_h, 16, C_CARD);
            mk_decor(card, 10, (row_h - 24) / 2, 6, 24, 3, br->color);

            mk_text(card, 22, (row_h - 24) / 2, 182, FT_SMALL, C_WHITE, ALIGN_LEFT, S(tp->name_off));

            /* Number of formulas in this topic */
            putn(hdr, tp->f_count, 1);
            mk_text(card, 202, (row_h - 24) / 2, 34, FT_SMALL, br->color, ALIGN_CENTER, hdr);

            lv_obj_add_event_cb(card, on_topic_tap, 0, s);
            s->row_btns[i] = card;
        }
        return;
    }

    /* ---- LEVEL 2: Formulas of Selected Topic (3 per page) ---- */
    const BranchRec *br = &BRANCHES[s->branch_idx];
    const TopicRec  *tp = &TOPICS[s->topic_idx];
    u8 pages = (u8)((tp->f_count + 2u) / 3u);
    if (s->f_page >= pages) s->f_page = 0;

    p = put(hdr, S(tp->name_off));
    p = put(p, " ");
    p = putn(p, (u32)s->f_page + 1u, 1);
    *p++ = '/';
    putn(p, pages, 1);
    mk_text(s->view, 0, 4, 256, FT_SMALL, br->color, ALIGN_CENTER, hdr);

    u16 base = (u16)(tp->f_start + (u16)s->f_page * 3u);
    for (u8 k = 0; k < 3; k++) {
        u16 idx = (u16)(base + k);
        if (idx >= tp->f_start + tp->f_count) break;
        const FormulaRec *fr = &FORMULAS[idx];

        lv_obj_t *fc = mk_decor(s->view, 6, 34 + (i32)k * 100, 244, 92, 18, C_CARD);
        mk_decor(fc, 22, 0, 200, 3, 1, br->color);

        mk_text(fc, 0, 10, 244, FT_SMALL, br->color, ALIGN_CENTER, S(fr->name_off));
        const void *eq_font = (fr->eq_len <= 14) ? FT_BTN : FT_SMALL;
        i32 eq_y = (fr->eq_len <= 14) ? 44 : 48;
        mk_text(fc, 0, eq_y, 244, eq_font, C_WHITE, ALIGN_CENTER, S(fr->eq_off));
    }

    if (pages > 1) {
        lv_obj_t *b_prev = mk_pill(s->view,   6, 340, 118, "< Ant",  0, on_prev_page, s);
        lv_obj_t *b_next = mk_pill(s->view, 132, 340, 118, "Prox >", 0, on_next_page, s);
        if (s->f_page == 0)         set_bg_color(b_prev, C_BTN_OFF);
        if (s->f_page + 1 >= pages) set_bg_color(b_next, C_BTN_OFF);
    } else {
        mk_pill(s->view, 6, 340, 244, "< Topicos", 0, on_back_topics, s);
    }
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
