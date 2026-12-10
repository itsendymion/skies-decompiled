typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct RouteList {
    s32 count_00;
    u8 pad_04[0x28];
    void *animations_2C[1];
} RouteList;

typedef struct RouteContext {
    u8 pad_00[0x1C];
    RouteList *list_1C;
} RouteContext;

typedef struct RouteTable {
    u8 pad_00[0x12];
    u16 index_12;
} RouteTable;

typedef struct Clock {
    s32 frame_00;
    u8 pad_04[0x20];
    s32 value_24;
} Clock;

typedef struct ClockHolder {
    u8 pad_00[0x10];
    Clock *clock_10;
} ClockHolder;

typedef struct ClockOwner {
    u8 pad_000[0x1C8];
    ClockHolder *holder_1C8;
} ClockOwner;

typedef struct OwnerLink {
    u8 pad_00[4];
    ClockOwner *owner_04;
} OwnerLink;

typedef struct OwnerHolder {
    u8 pad_00[0x10];
    OwnerLink *link_10;
} OwnerHolder;

extern const f32 lbl_80349D40;
extern const f32 lbl_80349D44;
extern s32 player_climbing_flag;
extern RouteTable *climb_end_volume;

extern void camera_set_enabled(s32 enabled);
extern void follower_place_beside_ship(void *state);
extern void player_object_draw(void *state);
extern void follower_sample_offset(void *output, void *state, void *animation, f32 frame);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void actor_note_selected_change(s32 event, void *state);
extern s32 ground_floor_named_mesh(void *position, void *target, u32 identifier, u16 value);

void player_ship_take_off(void *state) {
    u8 *bytes;
    u8 output[0x24];
    u8 saved[0x24];

    bytes = (u8 *)state;
    *(f32 *)(bytes + 0x190) = lbl_80349D40;

    words_copy_block(saved, bytes + 0x38, 0x24);
    words_copy_block(bytes + 0x38, bytes + 0x104, 0x24);
    follower_place_beside_ship(state);
    follower_sample_offset(output, state, *(void **)(bytes + 0xE8), *(f32 *)(bytes + 0x18C));
    player_object_draw(state);
    player_climbing_flag = 1;
    words_copy_block(bytes + 0x38, saved, 0x24);

    switch (*(u16 *)(bytes + 0x172)) {
    case 0:
        if (*(s32 *)(bytes + 0x198) == 1) {
            RouteList *list;

            *(f32 *)(bytes + 0x38) = *(f32 *)(bytes + 0x104) + *(f32 *)(output + 0x00);
            *(f32 *)(bytes + 0x3C) = *(f32 *)(bytes + 0x108) + *(f32 *)(output + 0x04);
            *(f32 *)(bytes + 0x40) = *(f32 *)(bytes + 0x10C) + *(f32 *)(output + 0x08);
            *(s32 *)(bytes + 0x44) = *(s32 *)(bytes + 0x110) + *(s32 *)(output + 0x0C);
            *(s32 *)(bytes + 0x48) = *(s32 *)(bytes + 0x114) + *(s32 *)(output + 0x10);
            *(s32 *)(bytes + 0x4C) = *(s32 *)(bytes + 0x118) + *(s32 *)(output + 0x14);
            *(f32 *)(bytes + 0x104) = *(f32 *)(bytes + 0x38);
            *(f32 *)(bytes + 0x108) = *(f32 *)(bytes + 0x3C);
            *(f32 *)(bytes + 0x10C) = *(f32 *)(bytes + 0x40);
            *(s32 *)(bytes + 0x110) = *(s32 *)(bytes + 0x44);
            *(s32 *)(bytes + 0x114) = *(s32 *)(bytes + 0x48);
            *(s32 *)(bytes + 0x118) = *(s32 *)(bytes + 0x4C);
            *(f32 *)(bytes + 0x1A0) = *(f32 *)(bytes + 0x18C);
            *(f32 *)(bytes + 0x18C) = lbl_80349D44;
            *(f32 *)(bytes + 0x1A4) = lbl_80349D44;
            *(s32 *)(bytes + 0x198) = 0;
            *(s32 *)(bytes + 0x19C) = 1;
            *(void **)(bytes + 0xF0) = *(void **)(bytes + 0xE8);
            list = (*(RouteContext **)(bytes + 0x1C8))->list_1C;
            *(void **)(bytes + 0xE8) = list->count_00 > climb_end_volume->index_12 + 10
                                           ? list->animations_2C[(s32)climb_end_volume->index_12]
                                           : 0;
            *(u16 *)(bytes + 0x172) = 0x10;
        }
        break;

    case 1:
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
        if (*(s32 *)(bytes + 0x198) != 1) {
            break;
        }
        actor_note_selected_change(1, state);
        *(s32 *)(bytes + 0x19C) = 1;
        *(f32 *)(bytes + 0x104) = *(f32 *)(bytes + 0x38);
        *(f32 *)(bytes + 0x108) = *(f32 *)(bytes + 0x3C);
        *(f32 *)(bytes + 0x10C) = *(f32 *)(bytes + 0x40);
        *(s32 *)(bytes + 0x110) = *(s32 *)(bytes + 0x44);
        *(s32 *)(bytes + 0x114) = *(s32 *)(bytes + 0x48);
        *(s32 *)(bytes + 0x118) = *(s32 *)(bytes + 0x4C);
        *(s32 *)(bytes + 0x44) = 0;
        *(s32 *)(bytes + 0x4C) = 0;
        *(u16 *)(bytes + 0x172) = 0x20;
        /* Falls through into the placement state. */

    case 0x20: {
        s32 value;

        if ((*(OwnerHolder **)(bytes + 0x1C4))->link_10->owner_04->holder_1C8->clock_10->frame_00 > 8) {
            value = (*(OwnerHolder **)(bytes + 0x1C4))->link_10->owner_04->holder_1C8->clock_10->value_24;
        } else {
            value = 0;
        }
        if (ground_floor_named_mesh(bytes + 0x38, *(void **)(bytes + 0x1B8), 0xFFFF, value) == 1) {
            *(u16 *)(bytes + 0x170) = 1;
            *(u16 *)(bytes + 0x172) = 0;
        }
        camera_set_enabled(1);
        break;
    }
    }
}
