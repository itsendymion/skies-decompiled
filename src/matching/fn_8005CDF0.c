typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8005CDF0TargetInner {
    u8 pad_00[0x4C];
    struct Fn8005CDF0TargetValue *value_4C;
} Fn8005CDF0TargetInner;

typedef struct Fn8005CDF0Target {
    u8 pad_00[0x24];
    Fn8005CDF0TargetInner *inner_24;
} Fn8005CDF0Target;

typedef struct Fn8005CDF0Source {
    u8 pad_00[0x10];
    u32 flags_10;
    s16 value_14;
    s16 value_16;
    u8 pad_18[0x4C];
    s16 value_64;
    u8 pad_66[0x12];
    s16 value_78;
} Fn8005CDF0Source;

typedef struct Fn8005CDF0Payload {
    u8 pad_00[0x68];
    u32 flags_68;
    u8 pad_6C[0x04];
    s16 count_70;
    s16 mode_72;
    u8 pad_74[0x04];
    Fn8005CDF0Target *target_78;
    u8 data_7C[0x38];
    Fn8005CDF0Source *source_B4;
} Fn8005CDF0Payload;

typedef struct Fn8005CDF0Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8005CDF0Payload *payload_24;
} Fn8005CDF0Task;

typedef struct Fn8005CDF0TargetValue {
    s8 byte_00;
    u8 pad_01[0xEB];
    u32 flags_EC;
} Fn8005CDF0TargetValue;

typedef struct Fn8005CDF0Globals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} Fn8005CDF0Globals;

typedef struct Fn8005CDF0GlobalObject {
    u8 pad_00[0x24];
    struct {
        u8 pad_00[0x3C];
        u32 flags_3C;
    } *inner_24;
} Fn8005CDF0GlobalObject;

typedef struct Fn8005CDF0Bits {
    u8 pad_00[0x48];
    u32 flags_48;
} Fn8005CDF0Bits;

extern Fn8005CDF0Globals battle_state;
extern Fn8005CDF0Bits battle_camera_globals;
extern Fn8005CDF0GlobalObject *lbl_80347394;
extern u32 lbl_803472F4;

extern void battle_character_resolve_partner(Fn8005CDF0Target *target);
extern void battle_mld_add_reference(s32 value);
extern void battle_mld_file_id_release(s32 value);
extern void battle_effect_attachment_matrix_create(s32 kind, Fn8005CDF0Target *target, s16 value, u8 *data);
extern void battle_effect_attachment_matrix_free(s32 kind, Fn8005CDF0Target *target, s16 value, u8 *data);
extern void battle_camera_release_body(s32 kind, Fn8005CDF0Payload *payload);
extern void battle_actors_limit_speed_overwrite(s32 first, s32 second);
extern void battle_actor_stop(s32 first, s32 second);
extern void battle_command_task_abort_check(Fn8005CDF0Source *source, u8 *state);
extern void battle_camera_mode1_orbit_from_params(Fn8005CDF0Payload *payload);
extern void battle_camera_mode0_place_from_params(Fn8005CDF0Payload *payload);

void battle_command_sys_camera2_task(Fn8005CDF0Task *task)
{
    Fn8005CDF0Payload *payload = task->payload_24;
    Fn8005CDF0Target *initial_target = payload->target_78;
    Fn8005CDF0TargetInner *inner = initial_target->inner_24;
    Fn8005CDF0TargetValue *value = inner->value_4C;

    if ((value->flags_EC & 0x00400000) != 0) {
        task->state_19 = 0xFA;
    } else {
        battle_character_resolve_partner(initial_target);
    }

    switch (task->state_19) {
    case 0:
        if ((lbl_80347394 != 0 &&
             (lbl_80347394->inner_24->flags_3C & 0x80) != 0) ||
            (lbl_803472F4 & 0x40000000) != 0) {
            task->state_19 = 3;
            return;
        }
        if ((payload->source_B4->flags_10 & 0x80000000) != 0 && lbl_80347394 == 0) {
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
            (payload->source_B4->flags_10 & 0x80000000) != 0 && lbl_80347394 == 0) {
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
            battle_actors_limit_speed_overwrite(((u8 *)value)[0], -1);
            battle_actor_stop(value->byte_00, 0);
        } else {
            battle_actors_limit_speed_overwrite(-1, -1);
        }
        goto update;
    case 0xF9:
    case 0xFA:
        battle_effect_attachment_matrix_free(2, payload->target_78, payload->source_B4->value_64, payload->data_7C);
        battle_camera_release_body(1, payload);
        if ((payload->source_B4->flags_10 & 0x80000000) != 0 && lbl_80347394 == 0) {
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
