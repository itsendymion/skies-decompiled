typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RingEmitterEntriesInitVec3 {
    f32 x;
    f32 y;
    f32 z;
} RingEmitterEntriesInitVec3;

typedef struct RingEmitterEntriesInitEntry {
    RingEmitterEntriesInitVec3 position_00;
    s32 angle_0C;
    s32 phase_10;
    f32 span_14;
} RingEmitterEntriesInitEntry;

typedef struct RingEmitterEntriesInitFrame {
    u8 pad_00[0x68];
    f32 scale_68;
    u8 pad_6C[0x14];
    s32 mode_80;
    u8 pad_84[0x54];
    u32 depth_D8;
} RingEmitterEntriesInitFrame;

typedef struct RingEmitterEntriesInitLink {
    u8 pad_00[0x10];
    RingEmitterEntriesInitFrame *frame_10;
} RingEmitterEntriesInitLink;

typedef struct RingEmitterEntriesInitObject {
    u8 pad_000[0x1C8];
    RingEmitterEntriesInitLink *link_1C8;
    u8 pad_1CC[0x30];
    s16 depth_1FC;
    u8 pad_1FE[4];
    s16 spread_202;
    u8 pad_204[0x28];
    u16 count_22C;
    u8 pad_22E[0x2E];
    RingEmitterEntriesInitEntry *entries_25C;
} RingEmitterEntriesInitObject;

extern const RingEmitterEntriesInitVec3 ring_emitter_circle_centre;
extern const f32 lbl_80348F78;
extern const f32 lbl_80348F88;

extern s32 game_rand(void);
extern void point_on_horizontal_circle(RingEmitterEntriesInitVec3 *out, const RingEmitterEntriesInitVec3 *base, f32 scale, s32 angle);

void ring_emitter_entries_init(RingEmitterEntriesInitObject *object)
{
    s32 mode;
    RingEmitterEntriesInitEntry *entry;
    s32 i;
    RingEmitterEntriesInitFrame *frame;
    RingEmitterEntriesInitEntry *entries;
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
            point_on_horizontal_circle(&entry->position_00, &ring_emitter_circle_centre, scale, angle);
            entry->angle_0C = (s32)(lbl_80348F88 * (f32)angle);
            angle = (s32)((f32)angle + step);
        }
    }
}
