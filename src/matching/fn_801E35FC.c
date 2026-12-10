typedef int s32;

typedef void (*Func801E35FC)(void);

extern Func801E35FC font_loader_steps[3];
extern s32 font_loader_state;

/*
 * Steps the font loader: states 0..2 run font_loader_steps[state] (open/read,
 * wait, finish) and return 0; state 3 (loaded) returns 1.
 */
s32 font_loader_step(void) {
    s32 state = font_loader_state;

    if (state < 3) {
        font_loader_steps[state]();
        return 0;
    }

    return 1;
}
