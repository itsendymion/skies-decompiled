typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BattleCommandCharaBreakTaskEntity {
    u8 index_00;
    char pad_01[0x4F];
    u32 flags_50;
    char pad_54[0x98];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x70];
    float value_164;
} BattleCommandCharaBreakTaskEntity;

typedef struct BattleCommandCharaBreakTaskObject {
    char pad_00[0x24];
    struct BattleCommandCharaBreakTaskMiddle *middle_24;
} BattleCommandCharaBreakTaskObject;

typedef struct BattleCommandCharaBreakTaskMiddle {
    char pad_00[0x4C];
    BattleCommandCharaBreakTaskEntity *entity_4C;
} BattleCommandCharaBreakTaskMiddle;

typedef struct BattleCommandCharaBreakTaskConfig {
    char pad_00[0x10];
    u32 flags_10;
    s16 start_14;
    s16 end_16;
    char pad_18[0x12];
    s16 end_2A;
} BattleCommandCharaBreakTaskConfig;

typedef struct BattleCommandCharaBreakTaskWork {
    s16 counter_00;
    char pad_02[0x2];
    BattleCommandCharaBreakTaskObject *target_04;
    float value_08;
    float step_0C;
    u8 index_10;
    char pad_11[0x3];
    BattleCommandCharaBreakTaskConfig *target_14;
} BattleCommandCharaBreakTaskWork;

typedef struct BattleCommandCharaBreakTaskTask {
    char pad_00[0x19];
    u8 state_19;
    char pad_1A[0xA];
    BattleCommandCharaBreakTaskMiddle *middle_24;
} BattleCommandCharaBreakTaskTask;

typedef struct BattleCommandCharaBreakTaskGlobal {
    char pad_00[0x1C4];
    s32 count_1C4;
} BattleCommandCharaBreakTaskGlobal;

extern BattleCommandCharaBreakTaskGlobal battle_state;
extern void *battle_debug_root;
extern const float lbl_80348748;
extern const float lbl_80348784;
extern void *battle_character_record_history_value(void *arg0);
extern void battle_grid9_clear_value(u8 index);
extern int battle_character_id_exists(s8 index);
extern int battle_resources_ready(void);
extern void arena_free_list0_clone(void *arg0);

void battle_command_chara_break_task(BattleCommandCharaBreakTaskTask *task) {
    u8 state = task->state_19;
    BattleCommandCharaBreakTaskWork *work = (BattleCommandCharaBreakTaskWork *)task->middle_24->entity_4C;

    switch (state) {
    case 0:
    {
        BattleCommandCharaBreakTaskEntity *entity = work->target_04->middle_24->entity_4C;
        entity->flags_EC |= 0x00040000;
        work->index_10 = entity->index_00;
        task->state_19 = 1;
    }
    case 1:
        if (!battle_character_id_exists(work->index_10)) {
            task->state_19 = 0xFA;
            goto finish;
        }
        {
            BattleCommandCharaBreakTaskConfig *config = work->target_14;
            BattleCommandCharaBreakTaskEntity *current = work->target_04->middle_24->entity_4C;
            if (work->counter_00 == config->start_14) {
                work->step_0C = lbl_80348784 /
                                (float)(config->end_16 - config->start_14);
                current->flags_EC |= 0x20000000;
                current->flags_F0 |= 0x80000000;
                current->flags_50 |= 0x00040000;
                task->state_19 = 3;
            } else {
                current->value_164 = lbl_80348748;
                goto tick;
            }
        }
    case 3:
        if (!battle_character_id_exists(work->index_10)) {
            task->state_19 = 0xFA;
            goto finish;
        }
        {
            BattleCommandCharaBreakTaskEntity *current = work->target_04->middle_24->entity_4C;
            if (work->counter_00 >= work->target_14->end_16) {
                task->state_19 = 4;
                current->value_164 = lbl_80348784;
            } else {
                if (work->value_08 > lbl_80348784) {
                    work->value_08 += work->step_0C;
                }
                current->value_164 = work->value_08;
                goto tick;
            }
        }
    case 4:
        if (work->counter_00 < work->target_14->end_2A) {
            goto tick;
        }
        task->state_19 = 0xFA;
        /* fall through */
    case 0xFA:
        if (battle_character_id_exists(work->index_10)) {
            BattleCommandCharaBreakTaskEntity *owner = work->target_04->middle_24->entity_4C;
            if (battle_debug_root != 0) {
                owner->value_164 = lbl_80348748;
                owner->flags_EC &= ~0x20000000;
            }
            owner->flags_EC &= ~0x00040000;
            if ((work->target_14->flags_10 & 0x40000000) != 0) {
                task->state_19 = 5;
                owner->flags_EC |= 0x00000100;
                goto finish;
            }
        }
        arena_free_list0_clone(work);
        *((u8 *)task + 0x18) |= 0x40;
        battle_state.count_1C4--;
        goto done;
    case 2:
        break;
    case 5:
        if (battle_resources_ready()) {
            BattleCommandCharaBreakTaskEntity *current = work->target_04->middle_24->entity_4C;
            battle_character_record_history_value(current);
            battle_grid9_clear_value(current->index_00);
            current->flags_EC |= 0x00400000;
            arena_free_list0_clone(work);
            *((u8 *)task + 0x18) |= 0x40;
            battle_state.count_1C4--;
            goto done;
        }
        goto done;
    default:
        break;
    }

tick:
    work->counter_00++;
    return;

finish:
done:
    return;
}
