typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80066028Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn80066028Vec3;

typedef struct Fn80066028Object Fn80066028Object;

typedef struct Fn80066028Target {
    s8 id_00;
    char pad_01[0x1DB];
    Fn80066028Object *link_1DC;
} Fn80066028Target;

typedef struct Fn80066028Payload {
    char pad_00[0x12];
    s16 state_12;
    char pad_14[0xD0];
    s16 field_E4;
    s16 field_E6;
    char pad_E8[8];
    u32 flags_F0;
    char pad_F4[4];
    Fn80066028Vec3 position_F8;
    char pad_104[0x30];
    u32 field_134;
} Fn80066028Payload;

typedef struct Fn80066028Nested {
    char pad_00[0x30];
    void *field_30;
} Fn80066028Nested;

typedef struct Fn80066028Container {
    char pad_00[0x10];
    Fn80066028Nested *field_10;
    char pad_14[8];
    Fn80066028Vec3 position_1C;
    char pad_28[4];
    s32 field_2C;
    char pad_30[0x1C];
    void *field_4C;
} Fn80066028Container;

struct Fn80066028Object {
    char pad_00[0x24];
    Fn80066028Container *field_24;
};

typedef struct Fn80066028Shared {
    char pad_00[0x6C];
    f32 timer_6C;
    char pad_70[0xC];
    u32 flags_7C;
    char pad_80[0xE];
    s16 field_8E;
    s16 field_90;
} Fn80066028Shared;

extern Fn80066028Shared *battle_cut_record;
extern void *lbl_80347394;
extern s32 battle_setup[];

extern Fn80066028Object *battle_character_find_by_id_or_first(s8 index);
extern void battle_object_table_float_pair(Fn80066028Object *object, f32 *first, f32 *second);
extern void battle_vector_copy(Fn80066028Vec3 *source, Fn80066028Vec3 *destination);
extern void battle_character_restart_looping_motion(Fn80066028Object *object);
extern void battle_match_dispatch_entry_table(Fn80066028Object *object, void *data);
extern s16 battle_match_dispatch_temporary_selectors(Fn80066028Object *object, s32 kind, s32 flag, void *data);
extern void battle_character_seed_motion_scalars(Fn80066028Object *object);
extern void battle_character_start_action_motion(Fn80066028Object *object, s32 kind, s32 value);
extern s8 battle_actor_choose_record_for_motion(Fn80066028Object *object, s32 kind, s16 *slot, s32 value);
extern void battle_actor_start_motion(Fn80066028Object *object, s16 slot);
extern s32 battle_actor_pending_bit31_done(Fn80066028Object *object);
extern void battle_cut_draw_character(Fn80066028Object *object, s16 value);

void battle_cut_partner_task(Fn80066028Object *object)
{
    Fn80066028Container *container;
    Fn80066028Payload *payload;
    Fn80066028Target *target;
    s16 result;
    s16 slot;

    container = object->field_24;
    payload = container->field_4C;
    target = battle_character_find_by_id_or_first((s8)battle_cut_record->field_90)->field_24->field_4C;
    switch (payload->state_12) {
    case 0:
        battle_object_table_float_pair(target->link_1DC, &container->position_1C.x, &container->position_1C.z);
        battle_vector_copy(&container->position_1C, &payload->position_F8);
        if (target->link_1DC != 0) {
            container->field_2C = battle_setup[target->id_00 * 4 + 9];
        }
        battle_character_restart_looping_motion(object);
        battle_match_dispatch_entry_table(object, object->field_24->field_10->field_30);
        result = battle_match_dispatch_temporary_selectors(object, 0x1E, 0, object->field_24->field_10->field_30);
        battle_character_seed_motion_scalars(object);
        if (lbl_80347394 != 0) {
            payload->state_12 = 2;
            break;
        }
        if (result == 0) {
            if (battle_cut_record->field_8E == -1) {
                battle_character_start_action_motion(object, 2, -1);
            } else {
                battle_character_start_action_motion(object, 0x1D, battle_cut_record->field_8E);
            }
            payload->state_12 = 2;
            payload->flags_F0 |= 0x80000000;
        } else {
            payload->flags_F0 |= 0x10000000U;
            payload->state_12 = 2;
            payload->flags_F0 |= 0x80000000;
        }
        /* fall through */
    case 2:
        battle_cut_record->timer_6C += 0.05f;
        if (battle_cut_record->timer_6C >= 0.0f) {
            battle_cut_record->timer_6C = 0.0f;
            payload->flags_F0 &= ~0x80000000;
            battle_cut_record->flags_7C &= ~0x10000000U;
            if (battle_actor_choose_record_for_motion(object, 1, &slot, -1) == 2) {
                battle_actor_start_motion(object, slot);
                payload->state_12 = 1;
            } else {
                battle_character_restart_looping_motion(object);
                payload->state_12 = 3;
            }
        }
        break;
    case 1:
        if (battle_actor_pending_bit31_done(object) != 0) {
            battle_character_restart_looping_motion(object);
            payload->state_12 = 3;
        }
        break;
    case 3:
        payload->field_134 = 1;
        break;
    case 4:
        break;
    }
    switch (payload->state_12) {
    case 2:
        battle_cut_draw_character(object, payload->field_E6);
        break;
    default:
        battle_cut_draw_character(object, payload->field_E4);
        break;
    }
}
