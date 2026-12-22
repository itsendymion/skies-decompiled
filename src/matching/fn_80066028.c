typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCutPartnerTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleCutPartnerTaskVec3;

typedef struct BattleCutPartnerTaskObject BattleCutPartnerTaskObject;

typedef struct BattleCutPartnerTaskTarget {
    s8 id_00;
    char pad_01[0x1DB];
    BattleCutPartnerTaskObject *link_1DC;
} BattleCutPartnerTaskTarget;

typedef struct BattleCutPartnerTaskPayload {
    char pad_00[0x12];
    s16 state_12;
    char pad_14[0xD0];
    s16 field_E4;
    s16 field_E6;
    char pad_E8[8];
    u32 flags_F0;
    char pad_F4[4];
    BattleCutPartnerTaskVec3 position_F8;
    char pad_104[0x30];
    u32 field_134;
} BattleCutPartnerTaskPayload;

typedef struct BattleCutPartnerTaskNested {
    char pad_00[0x30];
    void *field_30;
} BattleCutPartnerTaskNested;

typedef struct BattleCutPartnerTaskContainer {
    char pad_00[0x10];
    BattleCutPartnerTaskNested *field_10;
    char pad_14[8];
    BattleCutPartnerTaskVec3 position_1C;
    char pad_28[4];
    s32 field_2C;
    char pad_30[0x1C];
    void *field_4C;
} BattleCutPartnerTaskContainer;

struct BattleCutPartnerTaskObject {
    char pad_00[0x24];
    BattleCutPartnerTaskContainer *field_24;
};

typedef struct BattleCutPartnerTaskShared {
    char pad_00[0x6C];
    f32 timer_6C;
    char pad_70[0xC];
    u32 flags_7C;
    char pad_80[0xE];
    s16 field_8E;
    s16 field_90;
} BattleCutPartnerTaskShared;

extern BattleCutPartnerTaskShared *battle_cut_record;
extern void *battle_debug_root;
extern s32 battle_setup[];

extern BattleCutPartnerTaskObject *battle_character_find_by_id_or_first(s8 index);
extern void battle_object_table_float_pair(BattleCutPartnerTaskObject *object, f32 *first, f32 *second);
extern void battle_vector_copy(BattleCutPartnerTaskVec3 *source, BattleCutPartnerTaskVec3 *destination);
extern void battle_character_restart_looping_motion(BattleCutPartnerTaskObject *object);
extern void battle_match_dispatch_entry_table(BattleCutPartnerTaskObject *object, void *data);
extern s16 battle_match_dispatch_temporary_selectors(BattleCutPartnerTaskObject *object, s32 kind, s32 flag, void *data);
extern void battle_character_seed_motion_scalars(BattleCutPartnerTaskObject *object);
extern void battle_character_start_action_motion(BattleCutPartnerTaskObject *object, s32 kind, s32 value);
extern s8 battle_actor_choose_record_for_motion(BattleCutPartnerTaskObject *object, s32 kind, s16 *slot, s32 value);
extern void battle_actor_start_motion(BattleCutPartnerTaskObject *object, s16 slot);
extern s32 battle_actor_pending_bit31_done(BattleCutPartnerTaskObject *object);
extern void battle_cut_draw_character(BattleCutPartnerTaskObject *object, s16 value);

void battle_cut_partner_task(BattleCutPartnerTaskObject *object)
{
    BattleCutPartnerTaskContainer *container;
    BattleCutPartnerTaskPayload *payload;
    BattleCutPartnerTaskTarget *target;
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
        if (battle_debug_root != 0) {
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
