typedef signed char s8;
typedef unsigned char u8;
typedef struct Root {
    u8 pad[0x24];
    u8 *bytes;
} Root;
extern Root *ship_fade_overlay;
extern const float lbl_8034A418, lbl_8034A41C, lbl_8034A420, lbl_8034A424;
extern void fade_queue_overlay_quad(float, float);
static inline void set_state(u8 value) {
    if (ship_fade_overlay)
        ship_fade_overlay->bytes[1] = value;
}
static inline void set_hidden(u8 value) {
    if (ship_fade_overlay)
        ship_fade_overlay->bytes[0] = value;
}
int ship_fade_state_update(void) {
    switch (*(s8 *)(ship_fade_overlay->bytes + 1)) {
    case 0:
        break;
    case 18:
        *(float *)(ship_fade_overlay->bytes + 4) = lbl_8034A418;
        *(s8 *)(ship_fade_overlay->bytes + 8) = 1;
        set_state(20);
        set_hidden(0);
        break;
    case 19:
        *(float *)(ship_fade_overlay->bytes + 4) = lbl_8034A41C;
        set_state(0);
        break;
    case 20:
        *(float *)(ship_fade_overlay->bytes + 4) +=
            lbl_8034A420 * *(s8 *)(ship_fade_overlay->bytes + 8);
        switch (*(s8 *)(ship_fade_overlay->bytes + 8)) {
        case 0:
            break;
        case 1:
            if (*(float *)(ship_fade_overlay->bytes + 4) >= lbl_8034A41C) {
                set_state(19);
                *(float *)(ship_fade_overlay->bytes + 4) = lbl_8034A41C;
            }
            break;
        case -1:
            if (*(float *)(ship_fade_overlay->bytes + 4) <= lbl_8034A418) {
                set_state(21);
                *(float *)(ship_fade_overlay->bytes + 4) = lbl_8034A418;
            }
            break;
        }
        break;
    case 21:
        *(float *)(ship_fade_overlay->bytes + 4) = lbl_8034A418;
        set_state(0);
        set_hidden(1);
        break;
    case 22:
        *(float *)(ship_fade_overlay->bytes + 4) = lbl_8034A41C;
        *(s8 *)(ship_fade_overlay->bytes + 8) = -1;
        set_state(20);
        break;
    }
    if (*(s8 *)(ship_fade_overlay->bytes) == 0)
        fade_queue_overlay_quad(*(float *)(ship_fade_overlay->bytes + 4), lbl_8034A424);
    return 1;
}
