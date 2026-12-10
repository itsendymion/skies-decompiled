typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800BF800Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn800BF800Vec3;

typedef struct Fn800BF800Entry {
    Fn800BF800Vec3 position_00;
    s32 angle_0C;
    s32 phase_10;
    f32 span_14;
} Fn800BF800Entry;

typedef struct Fn800BF800Frame {
    u8 pad_00[0x68];
    f32 scale_68;
    u8 pad_6C[0x14];
    s32 mode_80;
    u8 pad_84[0x54];
    u32 depth_D8;
} Fn800BF800Frame;

typedef struct Fn800BF800Link {
    u8 pad_00[0x10];
    Fn800BF800Frame *frame_10;
} Fn800BF800Link;

typedef struct Fn800BF800Object {
    u8 pad_000[0x1C8];
    Fn800BF800Link *link_1C8;
    u8 pad_1CC[0x30];
    s16 depth_1FC;
    u8 pad_1FE[4];
    s16 spread_202;
    u8 pad_204[0x28];
    u16 count_22C;
    u8 pad_22E[0x2E];
    Fn800BF800Entry *entries_25C;
} Fn800BF800Object;

extern const Fn800BF800Vec3 lbl_802B11C8;
extern const f32 lbl_80348F78;
extern const f32 lbl_80348F88;

extern s32 game_rand(void);
extern void point_on_horizontal_circle(Fn800BF800Vec3 *out, const Fn800BF800Vec3 *base, f32 scale, s32 angle);

void ring_emitter_entries_init(Fn800BF800Object *object)
{
    s32 mode;
    Fn800BF800Entry *entry;
    s32 i;
    Fn800BF800Frame *frame;
    Fn800BF800Entry *entries;
    s32 angle;
    s16 spread;
    u32 depth;
    f32 scale;
    f32 step;

    frame = object->link_1C8->frame_10;
    depth = frame->depth_D8;
    object->depth_1FC = depth != 0 ? depth : -1;
    i = 0;
    angle = 0;
    entries = object->entries_25C;
    scale = frame->scale_68;
    mode = frame->mode_80;
    spread = object->spread_202;
    entry = entries;
    if (entries != 0) {
        step = entries->span_14 / (f32)object->count_22C;
    }
    for (; i < object->count_22C; i++, entry++) {
        if (i == 0) {
            entry->phase_10 = 0;
        } else {
            entry->phase_10 = (s32)((f32)spread * (lbl_80348F78 * (f32)game_rand()));
        }
        if (mode == 0) {
            point_on_horizontal_circle(&entry->position_00, &lbl_802B11C8, scale, angle);
            entry->angle_0C = (s32)(lbl_80348F88 * (f32)angle);
            angle = (s32)((f32)angle + step);
        }
    }
}
