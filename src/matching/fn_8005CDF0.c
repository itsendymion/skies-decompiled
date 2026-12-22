typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandSysCamera2TaskTargetInner {
    u8 pad_00[0x4C];
    struct BattleCommandSysCamera2TaskTargetValue *value_4C;
} BattleCommandSysCamera2TaskTargetInner;

typedef struct BattleCommandSysCamera2TaskTarget {
    u8 pad_00[0x24];
    BattleCommandSysCamera2TaskTargetInner *inner_24;
} BattleCommandSysCamera2TaskTarget;

typedef struct BattleCommandSysCamera2TaskSource {
    u8 pad_00[0x10];
    u32 flags_10;
    s16 value_14;
    s16 value_16;
    u8 pad_18[0x4C];
    s16 value_64;
    u8 pad_66[0x12];
    s16 value_78;
} BattleCommandSysCamera2TaskSource;

typedef struct BattleCommandSysCamera2TaskPayload {
    u8 pad_00[0x68];
    u32 flags_68;
    u8 pad_6C[0x04];
    s16 count_70;
    s16 mode_72;
    u8 pad_74[0x04];
    BattleCommandSysCamera2TaskTarget *target_78;
    u8 data_7C[0x38];
    BattleCommandSysCamera2TaskSource *source_B4;
} BattleCommandSysCamera2TaskPayload;

typedef struct BattleCommandSysCamera2TaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandSysCamera2TaskPayload *payload_24;
} BattleCommandSysCamera2TaskTask;

typedef struct BattleCommandSysCamera2TaskTargetValue {
    s8 byte_00;
    u8 pad_01[0xEB];
    u32 flags_EC;
} BattleCommandSysCamera2TaskTargetValue;

typedef struct BattleCommandSysCamera2TaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandSysCamera2TaskGlobals;

typedef struct BattleCommandSysCamera2TaskGlobalObject {
    u8 pad_00[0x24];
    struct {
        u8 pad_00[0x3C];
        u32 flags_3C;
    } *inner_24;
} BattleCommandSysCamera2TaskGlobalObject;

typedef struct BattleCommandSysCamera2TaskBits {
    u8 pad_00[0x48];
    u32 flags_48;
} BattleCommandSysCamera2TaskBits;

extern BattleCommandSysCamera2TaskGlobals battle_state;
extern BattleCommandSysCamera2TaskBits battle_camera_globals;
extern BattleCommandSysCamera2TaskGlobalObject *battle_debug_root;
extern u32 battle_debug_flags;

extern void battle_character_resolve_partner(BattleCommandSysCamera2TaskTarget *target);
extern void battle_mld_add_reference(s32 value);
extern void battle_mld_file_id_release(s32 value);
extern void battle_effect_attachment_matrix_create(s32 kind, BattleCommandSysCamera2TaskTarget *target, s16 value, u8 *data);
extern void battle_effect_attachment_matrix_free(s32 kind, BattleCommandSysCamera2TaskTarget *target, s16 value, u8 *data);
extern void battle_camera_release_body(s32 kind, BattleCommandSysCamera2TaskPayload *payload);
extern void battle_characters_set_fade_near_eye(s32 first, s32 second);
extern void battle_character_unfade(s32 first, s32 second);
extern void battle_command_task_abort_check(BattleCommandSysCamera2TaskSource *source, u8 *state);
extern void battle_camera_mode1_orbit_from_params(BattleCommandSysCamera2TaskPayload *payload);
extern void battle_camera_mode0_place_from_params(BattleCommandSysCamera2TaskPayload *payload);

void battle_command_sys_camera2_task(BattleCommandSysCamera2TaskTask *task)
{
    BattleCommandSysCamera2TaskPayload *payload = task->payload_24;
    BattleCommandSysCamera2TaskTarget *initial_target = payload->target_78;
    BattleCommandSysCamera2TaskTargetInner *inner = initial_target->inner_24;
    BattleCommandSysCamera2TaskTargetValue *value = inner->value_4C;

    if ((value->flags_EC & 0x00400000) != 0) {
        task->state_19 = 0xFA;
    } else {
        battle_character_resolve_partner(initial_target);
    }

    switch (task->state_19) {
    case 0:
        if ((battle_debug_root != 0 &&
             (battle_debug_root->inner_24->flags_3C & 0x80) != 0) ||
            (battle_debug_flags & 0x40000000) != 0) {
            task->state_19 = 3;
            return;
        }
        if ((payload->source_B4->flags_10 & 0x80000000) != 0 && battle_debug_root == 0) {
            battle_mld_add_reference(1);
        }
        task->state_19 = 2;
        if ((payload->source_B4->flags_10 & 0x00080000) != 0) {
            battle_effect_attachment_matrix_create(2, payload->target_78, payload->source_B4->value_64, payload->data_7C);
            goto update;
        }
        goto state2;
    case 1:
        goto update;
    case 2:
    state2:
        if (payload->count_70 >= payload->source_B4->value_14 &&
            (payload->source_B4->flags_10 & 0x80000000) != 0 && battle_debug_root == 0) {
            u32 flags = battle_camera_globals.flags_48;
            flags |= 0x40000000;
            battle_camera_globals.flags_48 = flags;
        }
        if (payload->source_B4->value_14 < payload->source_B4->value_16 &&
            payload->count_70 >= payload->source_B4->value_16) {
            task->state_19 = 0xFA;
            return;
        }
        if ((payload->flags_68 & 0x20000000) != 0) {
            task->state_19 = 0xFA;
            return;
        }
        switch (payload->source_B4->value_78) {
        case 0:
            battle_camera_mode0_place_from_params(payload);
            break;
        case 1:
            battle_camera_mode1_orbit_from_params(payload);
            break;
        default:
            break;
        }
        if ((payload->source_B4->flags_10 & 0x8000) == 0) {
            battle_characters_set_fade_near_eye(((u8 *)value)[0], -1);
            battle_character_unfade(value->byte_00, 0);
        } else {
            battle_characters_set_fade_near_eye(-1, -1);
        }
        goto update;
    case 0xF9:
    case 0xFA:
        battle_effect_attachment_matrix_free(2, payload->target_78, payload->source_B4->value_64, payload->data_7C);
        battle_camera_release_body(1, payload);
        if ((payload->source_B4->flags_10 & 0x80000000) != 0 && battle_debug_root == 0) {
            battle_mld_file_id_release(1);
        }
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    case 3:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

update:
    if (payload->source_B4->value_14 < payload->source_B4->value_16 &&
        payload->count_70 >= payload->source_B4->value_16) {
        task->state_19 = 0xFA;
        return;
    }
    if ((payload->flags_68 & 0x20000000) != 0) {
        task->state_19 = 0xFA;
        return;
    }
    if ((s32)task->state_19 >= 2 || (s32)task->state_19 < 0) {
        payload->count_70++;
    }
    battle_command_task_abort_check(payload->source_B4, (u8 *)&task->state_19);
}
