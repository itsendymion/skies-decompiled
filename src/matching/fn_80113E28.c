typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct SpawnRecord {
    Vec3 position;
    u8 pad_0C[0x0C];
    f32 field_18;
    u32 field_1C;
    u32 field_20;
    f32 field_24;
    u32 field_28;
    u32 field_2C;
} SpawnRecord;

typedef struct RouteDescriptor {
    u8 pad_00[0x12];
    u16 type_12;
    u8 pad_14[4];
    Vec3 *position_18;
    u8 pad_1C[4];
    u8 *source_20;
} RouteDescriptor;

typedef struct RouteChild {
    u8 pad_00[0x2A];
    u16 identifier_2A;
} RouteChild;

extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern const f32 lbl_80349D5C;
__declspec(section ".sdata2") extern const double lbl_80349D60;
extern const f32 lbl_80349D68;
extern s32 ladder_wait_ignore_stick;
extern s32 player_climbing_flag;
extern RouteDescriptor *player_climb_volume;

extern void camera_set_enabled(s32 enabled);
extern void player_object_draw_with_follower(void *state);
extern void follower_place_beside_ship(void *state);
extern void player_object_draw(void *state);
extern void follower_sample_offset(void *output, void *state, void *animation, f32 frame);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void actor_note_selected_change(s32 event, void *state);
extern s32 script_object_queue_path_follow(u32 identifier, u32 count, const void *record, ...);
extern s32 script_object_queue_tag0a(u32 identifier, const Vec3 *position,
                       u32 field_28, u32 field_2C, u32 field_30, s32 amount);
extern s32 script_task_queue_tag0d(u32 identifier);

void player_ship_dock_at_stop(void *state) {
    u8 *bytes;
    u8 output[0x24];
    SpawnRecord record;
    u8 saved[0x24];
    Vec3 effect;
    f32 scale;
    u16 mode;

    bytes = (u8 *)state;
    *(f32 *)(bytes + 0x190) = lbl_80349D40;
    ladder_wait_ignore_stick = 0;

    mode = *(u16 *)(bytes + 0x172);
    if (mode == 0 || mode == 1) {
        player_object_draw_with_follower(state);
    } else {
        words_copy_block(saved, bytes + 0x38, 0x24);
        words_copy_block(bytes + 0x38, bytes + 0x104, 0x24);
        follower_place_beside_ship(state);
        follower_sample_offset(output, state, *(void **)(bytes + 0xE8),
                    *(f32 *)(bytes + 0x18C));
        player_object_draw(state);
        player_climbing_flag = 1;
        words_copy_block(bytes + 0x38, saved, 0x24);
    }

    mode = *(u16 *)(bytes + 0x172);
    switch (mode) {
    case 0:
        camera_set_enabled(0);
        record.position.x = player_climb_volume->position_18->x;
        record.position.y = *(f32 *)(bytes + 0x3C);
        record.position.z = player_climb_volume->position_18->z;
        record.field_18 = lbl_80349D68;
        record.field_1C = 2;
        record.field_20 = 0x7FFFFFFF;
        record.field_24 = lbl_80349D40;
        record.field_28 = ((RouteChild *)*(void **)(bytes + 0x1B8))->identifier_2A;
        record.field_2C = 1;
        script_object_queue_path_follow(0xFFFF, 1, &record);

        scale = lbl_80349D5C;
        effect.x = lbl_80349D44;
        {
            u32 raw_value;
            raw_value = *(u32 *)(player_climb_volume->source_20 + 4);
            effect.y = scale * (f32)(s32)(raw_value & 0xFFFF);
        }
        effect.z = lbl_80349D44;
        script_object_queue_tag0a(0xFFFF, &effect, 0, 2, 0x7FFFFFFF, 0xC8);
        script_task_queue_tag0d(0xFFFF);
        *(u16 *)(bytes + 0x172) = 1;
        break;

    case 1:
        actor_note_selected_change(player_climb_volume->type_12 + 7, state);
        *(f32 *)(bytes + 0x104) = *(f32 *)(bytes + 0x38);
        *(f32 *)(bytes + 0x108) = *(f32 *)(bytes + 0x3C);
        *(f32 *)(bytes + 0x10C) = *(f32 *)(bytes + 0x40);
        *(s32 *)(bytes + 0x110) = *(s32 *)(bytes + 0x44);
        *(s32 *)(bytes + 0x114) = *(s32 *)(bytes + 0x48);
        *(s32 *)(bytes + 0x118) = *(s32 *)(bytes + 0x4C);
        *(u16 *)(bytes + 0x172) = 5;
        break;

    case 5:
        if (*(s32 *)(bytes + 0x19C) == 1) {
            *(u16 *)(bytes + 0x172) = 0x10;
        }
        break;

    case 0x10:
        *(f32 *)(bytes + 0x38) = *(f32 *)(bytes + 0x104) + *(f32 *)(output + 0x00);
        *(f32 *)(bytes + 0x3C) = *(f32 *)(bytes + 0x108) + *(f32 *)(output + 0x04);
        *(f32 *)(bytes + 0x40) = *(f32 *)(bytes + 0x10C) + *(f32 *)(output + 0x08);
        *(s32 *)(bytes + 0x44) = *(s32 *)(bytes + 0x110) + *(s32 *)(output + 0x0C);
        *(s32 *)(bytes + 0x48) = *(s32 *)(bytes + 0x114) + *(s32 *)(output + 0x10);
        *(s32 *)(bytes + 0x4C) = *(s32 *)(bytes + 0x118) + *(s32 *)(output + 0x14);
        if (*(s32 *)(bytes + 0x198) == 1) {
            actor_note_selected_change(0x1D, state);
            *(f32 *)(bytes + 0x18C) = *(f32 *)(bytes + 0x190);
            *(s32 *)(bytes + 0x19C) = 1;
            *(u16 *)(bytes + 0x170) = 9;
            *(u16 *)(bytes + 0x172) = 0;
            *(f32 *)(bytes + 0x104) = *(f32 *)(bytes + 0x38);
            *(f32 *)(bytes + 0x108) = *(f32 *)(bytes + 0x3C);
            *(f32 *)(bytes + 0x10C) = *(f32 *)(bytes + 0x40);
            *(s32 *)(bytes + 0x110) = *(s32 *)(bytes + 0x44);
            *(s32 *)(bytes + 0x114) = *(s32 *)(bytes + 0x48);
            *(s32 *)(bytes + 0x118) = *(s32 *)(bytes + 0x4C);
        }
        break;
    }
}
