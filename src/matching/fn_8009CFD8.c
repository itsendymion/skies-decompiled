typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern const f32 lbl_80348D58;
extern const f32 lbl_80348D5C;
extern const f32 lbl_80348D60;
extern const f32 lbl_80348D64;

extern void number_popup_draw(f32 x, f32 width, f32 height, u32 texture, s32 size, s32 count, s32 alpha);

/* Fish-point texture cache (owned by the fish_point_popup_register unit): timers, reference
 * counts, textures and animation states, translation-unit-local in retail. */
static s32 fish_point_popup_timers[6];
static s32 lbl_803033C8[6];
static u32 lbl_803033E0[6];
static s32 lbl_803033F8[6];

/* Matching-only emission-order aid: the unit's earlier functions touch the
 * tables in address order; the selector drops this text. */
void *fn_8009CFD8_table(s32 which)
{
    switch (which) {
    case 0:
        return fish_point_popup_timers;
    case 1:
        return lbl_803033C8;
    case 2:
        return lbl_803033E0;
    default:
        return lbl_803033F8;
    }
}

void fish_point_popups_draw(void)
{
    s32 *timer = fish_point_popup_timers;
    s32 *state = lbl_803033F8;
    s32 *count = lbl_803033C8;
    u32 *texture = lbl_803033E0;
    s32 i;
    s32 x = 0x104;
    f32 width;
    f32 height;
    s32 size;
    s32 alpha;

    for (i = 0; i < 6; i++, x -= 0x23, timer++, state++, count++, texture++) {
        if (*timer > 0) {
            switch (*state) {
            case 0:
            case 1:
            case 2:
                width = lbl_80348D58 * (f32)(*state + 1);
                height = width;
                number_popup_draw((f32)x, width, height, *texture, (*state + 1) * 0x32, *count, 0xFF);
                (*state)++;
                break;
            case 3:
                if (*timer > 0x2D) {
                    alpha = (*timer - 0x2D) * 0x32;
                } else {
                    alpha = 0;
                }
                if (*timer >= 5) {
                    size = 0xFF;
                    width = lbl_80348D5C;
                    height = lbl_80348D60 * (f32)(*timer - 5) + width;
                } else {
                    size = *timer * 0x32;
                    height = lbl_80348D64 * (f32)*timer;
                    width = height;
                }
                number_popup_draw((f32)x, width, height, *texture, size, *count, alpha);
                (*timer)--;
                if (*timer == 0) {
                    *state = 0;
                }
                break;
            }
        }
    }
}
