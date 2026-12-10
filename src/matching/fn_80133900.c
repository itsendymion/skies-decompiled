typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80133900Arg {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} Fn80133900Arg;

typedef struct Fn80133900Child {
    u8 pad00[4];
    f32 base_04;
    u8 pad08[4];
    f32 height_0C;
    u8 pad10[4];
    u32 color_14;
} Fn80133900Child;

typedef struct Fn80133900Object {
    u8 pad00[4];
    Fn80133900Child *child_04;
} Fn80133900Object;

typedef struct Fn80133900Record {
    Fn80133900Object *object;
} Fn80133900Record;

typedef struct Fn80133900Progress {
    u8 pad00[0x10];
    s32 current_10;
    s32 total_14;
} Fn80133900Progress;

typedef struct Fn80133900State {
    u8 pad00[0x24];
    Fn80133900Progress *progress_24;
    Fn80133900Record *records_28;
} Fn80133900State;

extern Fn80133900State *ship_menu_panel;

extern void packed_colour_scale_bytes(u32 color, u8 *bytes, f32 rgb, f32 alpha);
extern void ship_draw_sprite_group_context_f4(Fn80133900Arg *arg);

static inline u32 fn_80133900_pack(const u8 *bytes)
{
    return ((u32)bytes[0] << 24) + ((u32)bytes[1] << 16) + ((u32)bytes[2] << 8) + bytes[3];
}

void ship_results_panel_draw(void)
{
    u8 bytes[4];
    Fn80133900Arg arg;
    Fn80133900Object *object;
    Fn80133900Progress *progress;
    f32 ratio;
    s32 offset;
    s32 i;

    for (i = 0, offset = 0; i < 11; i++, offset += 4) {
        if (i >= 0 && i < 7) {
            arg.list = *(void **)((u8 *)ship_menu_panel->records_28 + offset);
            arg.field04 = 0.0001f * (f32)i + -1.3f;
            arg.field08 = 1.0f;
            arg.flags = 0;
            arg.mode = 0;
            arg.field14 = 1.0f;
            arg.field18 = 1.0f;
        } else if (i == 10) {
            progress = ship_menu_panel->progress_24;
            ratio = (f32)progress->current_10 / (f32)progress->total_14;
            arg.list = *(void **)((u8 *)ship_menu_panel->records_28 + offset);
            object = arg.list;
            object->child_04->height_0C = 80.0f * ratio + object->child_04->base_04;
            packed_colour_scale_bytes(((Fn80133900Object *)arg.list)->child_04->color_14, bytes, 1.0f, 1.0f);
            if (ratio > 0.5f) {
                bytes[0] = 0xFA;
                bytes[3] = 0x20;
                bytes[1] = (s32)(376.0f * (1.0f - ratio)) + 0x20;
                bytes[2] = 0xFA - (s32)(100.0f * (1.0f - ratio));
            } else {
                bytes[0] = 0xFA;
                bytes[3] = 0x20;
                bytes[1] = (s32)(30.0f * (1.0f - 2.0f * ratio)) + 0xDC;
                bytes[2] = 0xC8 - (s32)(168.0f * (1.0f - 2.0f * ratio));
            }
            ((Fn80133900Object *)arg.list)->child_04->color_14 = fn_80133900_pack(bytes);
            arg.field04 = 0.0001f * (f32)i + -1.3f;
            arg.field08 = 1.0f;
            arg.flags = 0;
            arg.mode = 1;
            arg.field14 = 1.0f;
            arg.field18 = 1.0f;
        } else {
            arg.list = *(void **)((u8 *)ship_menu_panel->records_28 + offset);
            arg.field04 = 0.0001f * (f32)i + -1.3f;
            arg.field08 = 1.0f;
            arg.flags = 0;
            arg.mode = 0;
            arg.field14 = 1.0f;
            arg.field18 = 1.0f;
        }
        ship_draw_sprite_group_context_f4(&arg);
    }
}
