typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct ResourcePair {
    s8 first;
    u8 second;
} ResourcePair;

extern void *shop_voice_handle;
extern ResourcePair panel_slide_sounds[];

extern void sound_request_stop_by_id(void *resource);
extern void *sound_effect_play(int first, int enabled, int second);

void menu_sound_play_replacing(s16 index) {
    void *resource;

    if (shop_voice_handle != 0) {
        if (shop_voice_handle != 0) {
            sound_request_stop_by_id(shop_voice_handle);
        }
        shop_voice_handle = 0;
    }

    if (index >= 27 || index == -1) {
        resource = 0;
    } else {
        resource = sound_effect_play(panel_slide_sounds[index].first, 1,
                               (s8)panel_slide_sounds[index].second);
    }

    shop_voice_handle = resource;
}
