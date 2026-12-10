typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EventDescriptor {
    float first;
    float second;
    float depth;
    float third;
    float fourth;
    u32 mode;
    void *callback;
    u32 *callback_template;
} EventDescriptor;

extern u32 lbl_802C39D0[5];
extern u8 lbl_803082D0[];
extern float lbl_8034BBB8;

extern float screen_depth_map_range(float value);
extern void sprite_draw_record(void *sprite, int frame, int mode, float depth);

void menu_draw_sprite_with_texture_table(float first, float second, float value)
{
    EventDescriptor descriptor;
    u32 callback_template[5];
    void *callback;

    callback_template[0] = lbl_802C39D0[0];
    callback_template[1] = lbl_802C39D0[1];
    callback_template[2] = lbl_802C39D0[2];
    callback_template[3] = lbl_802C39D0[3];
    callback_template[4] = lbl_802C39D0[4];
    callback = *(void **)(lbl_803082D0 + 0x10);

    if (callback != 0) {
        descriptor.first = first;
        descriptor.callback = callback;
        descriptor.callback_template = callback_template;
        descriptor.mode = 0;
        descriptor.third = lbl_8034BBB8;
        descriptor.fourth = lbl_8034BBB8;
        descriptor.second = second;

        sprite_draw_record(&descriptor, 0, 0x20, screen_depth_map_range(value));
    }
}
