typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct BattleCommandCharaColorTaskOwner {
    u8 pad_00[0x06];
    s16 flags_06;
    u8 pad_08[0x08];
    u8 alpha_10;
    u8 red_11;
    u8 green_12;
    u8 blue_13;
    f32 initial_14;
    f32 limit_18;
    f32 rate_in_1C;
    f32 rate_out_20;
    s16 in_start_24;
    s16 in_end_26;
    s16 out_start_28;
    s16 out_end_2A;
} BattleCommandCharaColorTaskOwner;

typedef struct BattleCommandCharaColorTaskTarget {
    u8 pad_000[0x164];
    f32 scale_164;
    u8 pad_168[0x2C];
    s32 active_194;
    u32 colour_198;
    f32 value_19C;
} BattleCommandCharaColorTaskTarget;

typedef struct BattleCommandCharaColorTaskHolder {
    u8 pad_00[0x4C];
    BattleCommandCharaColorTaskTarget *target_4C;
} BattleCommandCharaColorTaskHolder;

typedef struct BattleCommandCharaColorTaskObject {
    u8 pad_00[0x24];
    BattleCommandCharaColorTaskHolder *payload_24;
} BattleCommandCharaColorTaskObject;

typedef struct BattleCommandCharaColorTaskPayload {
    u16 frame_00;
    s16 mode_02;
    s32 flags_04;
    BattleCommandCharaColorTaskObject *object_08;
    BattleCommandCharaColorTaskOwner *owner_0C;
} BattleCommandCharaColorTaskPayload;

typedef struct BattleCommandCharaColorTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandCharaColorTaskPayload *payload_24;
} BattleCommandCharaColorTaskNode;

typedef struct {
    u8 pad_00[0x6C];
    s32 flags_6C;
    u8 pad_70[0x118];
    u32 colour_188;
    u8 pad_18C[0x38];
    s32 pending_1C4;
} BattleCommandCharaColorTaskGlobals;

extern BattleCommandCharaColorTaskGlobals battle_state;

extern void battle_mld_add_reference(s32 kind);
extern void battle_mld_file_id_release(s32 kind);
extern void battle_command_task_abort_check(void *owner, u8 *state);

void battle_command_chara_color_task(BattleCommandCharaColorTaskNode *node)
{
    BattleCommandCharaColorTaskPayload *payload = node->payload_24;
    BattleCommandCharaColorTaskTarget *target = payload->object_08->payload_24->target_4C;
    BattleCommandCharaColorTaskOwner *owner;
    s32 in_start;
    s32 out_start;
    u32 colour;
    s32 alpha;
    s32 limit;

    switch (node->state_19) {
    case 0:
        battle_mld_add_reference(1);
        node->state_19 = 1;
        payload->owner_0C->flags_06 |= 0x2000;
        /* fall through */
    case 1:
        in_start = payload->owner_0C->in_start_24;
        out_start = payload->owner_0C->out_start_28;
        if (in_start > out_start) {
            if (payload->frame_00 < out_start) {
                break;
            }
            node->state_19 = 2;
        } else {
            if (payload->frame_00 < in_start) {
                break;
            }
            node->state_19 = 2;
        }
        /* fall through */
    case 2:
        payload->flags_04 = payload->owner_0C->flags_06;
        owner = payload->owner_0C;
        colour = ((u32)owner->blue_13 << 24) | ((u32)owner->green_12 << 16) | ((u32)owner->red_11 << 8);
        if ((payload->flags_04 & 0x4000) == 0) {
            if ((battle_state.flags_6C & 0x80000) == 0) {
                battle_state.flags_6C |= 0x80000;
                battle_state.colour_188 = colour;
                payload->mode_02 = 1;
            } else if (battle_state.colour_188 != colour) {
                payload->mode_02 = 3;
            } else {
                payload->mode_02 = 2;
            }
        } else {
            payload->mode_02 = 4;
        }
        owner = payload->owner_0C;
        alpha = owner->alpha_10;
        limit = ((s32)(255.0f * target->scale_164) & 0xFF) + 0xFF;
        if (alpha > limit) {
            alpha = limit & 0xFF;
        }
        if (payload->mode_02 == 3 || payload->mode_02 == 4) {
            target->colour_198 = ((u32)owner->blue_13 << 24) | ((u32)owner->green_12 << 16) | ((u32)owner->red_11 << 8);
        } else {
            target->colour_198 = ((u32)owner->blue_13 << 24) | ((u32)owner->green_12 << 16) | ((u32)owner->red_11 << 8) | (u8)alpha;
            target->active_194 = 1;
        }
        target->value_19C = payload->owner_0C->initial_14;
        node->state_19 = 3;
        /* fall through */
    case 3:
        if (payload->frame_00 >= payload->owner_0C->in_start_24 && payload->frame_00 < payload->owner_0C->in_end_26) {
            target->value_19C += payload->owner_0C->rate_in_1C;
        }
        if (payload->frame_00 >= payload->owner_0C->out_start_28 && payload->frame_00 < payload->owner_0C->out_end_2A) {
            target->value_19C += payload->owner_0C->rate_out_20;
            if (target->value_19C < 0.0f) {
                node->state_19 = 250;
            }
        }
        if (target->value_19C > payload->owner_0C->limit_18) {
            target->value_19C = payload->owner_0C->limit_18;
        }
        if (target->value_19C < 0.0f) {
            target->value_19C = 0.0f;
        }
        if (payload->frame_00 > payload->owner_0C->in_end_26 && payload->frame_00 > payload->owner_0C->out_end_2A) {
            node->state_19 = 250;
        }
        break;
    case 249:
    case 250:
        battle_mld_file_id_release(1);
        if (payload->mode_02 == 1) {
            battle_state.flags_6C &= ~0x80000;
        }
        if (target->active_194 != 0) {
            target->active_194 = 0;
        }
        target->value_19C = 0.0f;
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->frame_00++;
    battle_command_task_abort_check(payload->owner_0C, &node->state_19);
}
