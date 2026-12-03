/*
 * vid_waitvbl sample for Dreamcast (KallistiOS)
 *
 * vid_waitvbl() は垂直帰線期間 (VBlank) の開始までビジーループで待つ関数です。
 * このサンプルでは毎フレーム vid_waitvbl() で VBlank を待ってから
 * フレームバッファに描画することで、
 *   - 1 フレーム = 1/60 秒 (NTSC) のタイミングで処理を進める
 *   - 走査中の画面を書き換えることによるちらつき・ティアリングを抑える
 * ことを示します。
 *
 * 操作:
 *   A ボタン     : vid_waitvbl() の ON / OFF 切り替え
 *                  (OFF にすると箱が猛スピードで動き、ちらつきます)
 *   START ボタン : 終了
 */

#include <kos.h>
#include <stdio.h>

#define SCREEN_W   640
#define SCREEN_H   480
#define BOX_SIZE   48
#define TEXT_Y     16
#define AREA_TOP   (TEXT_Y + BFONT_HEIGHT * 4)   /* 箱が動く領域の上端 */

static inline uint16_t rgb565(int r, int g, int b) {
    return (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}

static void fill_rect(int x, int y, int w, int h, uint16_t color) {
    for(int j = 0; j < h; j++) {
        uint16_t *line = vram_s + (y + j) * SCREEN_W + x;
        for(int i = 0; i < w; i++)
            line[i] = color;
    }
}

static void draw_text(int x, int y, const char *str) {
    bfont_draw_str(vram_s + y * SCREEN_W + x, SCREEN_W, true, str);
}

/* START と A の状態を読む。A は押した瞬間だけ true を返す */
static void read_input(bool *a_pressed, bool *start_pressed) {
    static uint32_t prev = 0;
    uint32_t now = 0;

    maple_device_t *cont = maple_enum_type(0, MAPLE_FUNC_CONTROLLER);
    if(cont) {
        cont_state_t *st = (cont_state_t *)maple_dev_status(cont);
        if(st)
            now = st->buttons;
    }

    *a_pressed = (now & CONT_A) && !(prev & CONT_A);
    *start_pressed = (now & CONT_START) != 0;
    prev = now;
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    vid_set_mode(DM_640x480, PM_RGB565);
    vid_clear(0, 0, 0);

    const uint16_t bg  = rgb565(0, 0, 64);
    const uint16_t box = rgb565(255, 200, 0);

    fill_rect(0, AREA_TOP, SCREEN_W, SCREEN_H - AREA_TOP, bg);
    draw_text(16, TEXT_Y, "KallistiOS vid_waitvbl() sample");
    draw_text(16, TEXT_Y + BFONT_HEIGHT * 2, "A: toggle vid_waitvbl  START: exit");

    int x = 0, y = AREA_TOP;
    int dx = 4, dy = 3;
    bool use_vbl = true;
    uint32_t frame = 0;
    uint64_t t0 = timer_ms_gettime64();
    uint32_t frames_in_sec = 0, fps = 0;
    char buf[64];

    for(;;) {
        bool a, start;
        read_input(&a, &start);
        if(start)
            break;
        if(a)
            use_vbl = !use_vbl;

        /* --- ここがポイント: VBlank の開始まで待つ --- */
        if(use_vbl)
            vid_waitvbl();

        /* 1 秒ごとに更新回数 (≒ フレームレート) を計測 */
        frames_in_sec++;
        uint64_t t = timer_ms_gettime64();
        if(t - t0 >= 1000) {
            fps = frames_in_sec;
            frames_in_sec = 0;
            t0 = t;
        }

        /* 前回の箱を消して、位置を更新して描き直す */
        fill_rect(x, y, BOX_SIZE, BOX_SIZE, bg);

        x += dx;
        y += dy;
        if(x < 0)                       { x = 0;                     dx = -dx; }
        if(x > SCREEN_W - BOX_SIZE)     { x = SCREEN_W - BOX_SIZE;   dx = -dx; }
        if(y < AREA_TOP)                { y = AREA_TOP;              dy = -dy; }
        if(y > SCREEN_H - BOX_SIZE)     { y = SCREEN_H - BOX_SIZE;   dy = -dy; }

        fill_rect(x, y, BOX_SIZE, BOX_SIZE, box);

        snprintf(buf, sizeof(buf), "vid_waitvbl: %-3s  frame:%8lu  loops/s:%7lu ",
                 use_vbl ? "ON" : "OFF",
                 (unsigned long)frame, (unsigned long)fps);
        draw_text(16, TEXT_Y + BFONT_HEIGHT, buf);

        frame++;
    }

    vid_clear(0, 0, 0);
    return 0;
}
