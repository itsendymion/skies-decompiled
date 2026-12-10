typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct ResourcePair {
    s8 first;
    u8 second;
} ResourcePair;

extern void *lbl_803471C0;
extern ResourcePair lbl_802C3AB0[];

extern void sound_request_stop_by_id(void *resource);
extern void *sound_effect_play(int first, int enabled, int second);

void menu_sound_play_replacing(s16 index) {
    void *resource;

    if (lbl_803471C0 != 0) {
        if (lbl_803471C0 != 0) {
            sound_request_stop_by_id(lbl_803471C0);
        }
        lbl_803471C0 = 0;
    }

    if (index >= 27 || index == -1) {
        resource = 0;
    } else {
        resource = sound_effect_play(lbl_802C3AB0[index].first, 1,
                               (s8)lbl_802C3AB0[index].second);
    }

    lbl_803471C0 = resource;
}
