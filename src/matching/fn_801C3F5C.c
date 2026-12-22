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

extern u32 textured_sprite_template[5];
extern u8 menu_resource_root[];
extern float lbl_8034BBB8;

extern float screen_depth_map_range(float value);
extern void sprite_draw_record(void *sprite, int frame, int mode, float depth);

void menu_draw_sprite_with_texture_table(float first, float second, float value)
{
    EventDescriptor descriptor;
    u32 callback_template[5];
    void *callback;

    callback_template[0] = textured_sprite_template[0];
    callback_template[1] = textured_sprite_template[1];
    callback_template[2] = textured_sprite_template[2];
    callback_template[3] = textured_sprite_template[3];
    callback_template[4] = textured_sprite_template[4];
    callback = *(void **)(menu_resource_root + 0x10);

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
