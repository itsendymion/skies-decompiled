typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleCommandAreaEffectTaskState {
    char pad_00[4];
    u8 type_04;
    char pad_05[0x55];
    u8 index_5A;
    char pad_5B[0x91];
    s32 flags_EC;
} BattleCommandAreaEffectTaskState;

typedef struct BattleCommandAreaEffectTaskStateHolder {
    char pad_00[0x4C];
    BattleCommandAreaEffectTaskState *state_4C;
} BattleCommandAreaEffectTaskStateHolder;

typedef struct BattleCommandAreaEffectTaskObjectInner {
    char pad_00[0x4C];
    BattleCommandAreaEffectTaskState *state_4C;
} BattleCommandAreaEffectTaskObjectInner;

typedef struct BattleCommandAreaEffectTaskObject {
    char pad_00[0x24];
    BattleCommandAreaEffectTaskObjectInner *inner_24;
} BattleCommandAreaEffectTaskObject;

typedef struct BattleCommandAreaEffectTaskPayload {
    s16 cursor_00;
    s16 values_02[8];
    u8 count_12;
    u8 pad_13;
    s8 index_14;
    char pad_15[3];
    BattleCommandAreaEffectTaskObject *object_18;
    char pad_1C[4];
    struct BattleCommandAreaEffectTaskResource *resource_20;
} BattleCommandAreaEffectTaskPayload;

typedef struct BattleCommandAreaEffectTaskResource {
    char pad_00[6];
    s16 flags_06;
    char pad_08[8];
    u32 flags_10;
    s16 min_14;
    s16 max_16;
    s16 x_18;
    s16 y_1A;
    char pad_1C[4];
    s16 x_20;
    s16 y_22;
} BattleCommandAreaEffectTaskResource;

typedef struct BattleCommandAreaEffectTaskTask {
    char pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    char pad_1A[0xA];
    BattleCommandAreaEffectTaskPayload *payload_24;
} BattleCommandAreaEffectTaskTask;

typedef struct BattleCommandAreaEffectTaskGlobals {
    char pad_00[0xC];
    void *field_0C;
    char pad_10[0x170];
    void *field_180;
    char pad_184[0x40];
    s32 count_1C4;
    u32 flags_1C8;
    u32 flags_1CC;
} BattleCommandAreaEffectTaskGlobals;

extern BattleCommandAreaEffectTaskGlobals battle_state;
extern BattleCommandAreaEffectTaskObject *battle_character_find_by_id_or_first(s8 index);
extern u8 battle_grid_collect_rectangle(BattleCommandAreaEffectTaskObject *object, s16 *values, s8 x,
                      s8 y, s32 zero, s8 enabled);
extern void battle_match_dispatch_list_nodes(BattleCommandAreaEffectTaskObject *object, s16 x, s16 y,
                        void *field_0C, void *field_180);
extern void battle_object_prepare_update(BattleCommandAreaEffectTaskObject *object, s16 x, s16 y, s32 one);
extern void battle_character_finish_history_entry(BattleCommandAreaEffectTaskState *state);

void battle_command_area_effect_task(BattleCommandAreaEffectTaskTask *task)
{
    s8 enabled = 0;
    BattleCommandAreaEffectTaskPayload *payload = task->payload_24;
    BattleCommandAreaEffectTaskState *state = payload->object_18->inner_24->state_4C;

    switch (task->state_19) {
    case 0:
        state->flags_EC |= 0x00080000;
        state->flags_EC |= 0x00040000;
        payload->index_14 = state->type_04;
        {
            BattleCommandAreaEffectTaskResource *resource = payload->resource_20;
            if ((resource->flags_10 & 0x00004000) != 0) {
                enabled = 1;
            }
            payload->count_12 = battle_grid_collect_rectangle(
                payload->object_18, payload->values_02,
                (s8)resource->x_20, (s8)resource->y_22, 0, (s8)enabled);
        }
        task->state_19 = 2;
        goto advance;

    case 2:
        if (payload->resource_20->min_14 < payload->resource_20->max_16) {
            if (payload->cursor_00 >= payload->resource_20->min_14) {
                BattleCommandAreaEffectTaskObject *object = battle_character_find_by_id_or_first(payload->index_14);
                battle_match_dispatch_list_nodes(object, payload->resource_20->x_18,
                            payload->resource_20->y_1A,
                            battle_state.field_0C,
                            battle_state.field_180);
                task->state_19 = 3;
            } else {
                goto advance;
            }
        } else {
            task->state_19 = 3;
        }
        /* fall through */

    case 3:
        if (payload->cursor_00 == payload->resource_20->max_16) {
            BattleCommandAreaEffectTaskState *object_state = state;
            s16 i = 0;
            while (i < (s8)payload->count_12) {
                BattleCommandAreaEffectTaskObject *object =
                    battle_character_find_by_id_or_first((s8)payload->values_02[i]);
                if ((payload->resource_20->flags_10 & 0x00008000) == 0) {
                    battle_match_dispatch_list_nodes(object, payload->resource_20->x_18,
                                (s16)(payload->resource_20->y_1A + 0x64),
                                battle_state.field_0C,
                                battle_state.field_180);
                }
                object_state->index_5A = (u8)payload->values_02[i];
                object_state->flags_EC |= 0x80;
                battle_object_prepare_update(payload->object_18, payload->resource_20->x_18,
                            payload->resource_20->y_1A, 1);
                ++i;
                object_state->flags_EC &= ~0x80;
            }
            task->state_19 = 0xFA;
        }
        goto advance;

    case 5:
        if ((battle_state.flags_1CC & 0x20) != 0) {
            task->state_19 = 3;
            payload->cursor_00 = payload->resource_20->max_16;
        }
        goto advance;

    case 0xFA:
        battle_character_finish_history_entry(state);
        task->flags_18 |= 0x40;
        --battle_state.count_1C4;
        break;

    default:
    advance:
        ++payload->cursor_00;
        if ((payload->resource_20->flags_06 & 0x2000) != 0) {
            if ((s32)task->state_19 >= 4 || (s32)task->state_19 < 2) {
                battle_state.flags_1CC |= 0x10;
            }
            if ((battle_state.flags_1CC & 0x80) != 0 &&
                (battle_state.flags_1CC & 0x20) == 0) {
                switch ((s32)task->state_19) {
                case 2:
                case 3:
                    task->state_19 = 5;
                    break;
                }
                goto advance_done;
            }
        }
        break;
    }

advance_done:
    ;
}
