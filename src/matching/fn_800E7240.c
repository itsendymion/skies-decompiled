typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleResultsAdvanceLevelUpQueueStats {
    s8 job_00;
    u8 bonus_01;
    u8 pad_02[2];
    s32 exp_04;
    s32 next_08;
} BattleResultsAdvanceLevelUpQueueStats;

typedef struct BattleResultsAdvanceLevelUpQueueRecord {
    s16 flags_00;
    u8 pad_02[2];
    u32 value_04;
    u32 value_08;
    u32 value_0C;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
} BattleResultsAdvanceLevelUpQueueRecord;

typedef struct BattleResultsAdvanceLevelUpQueueObject {
    u8 pad_00[4];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x60];
} BattleResultsAdvanceLevelUpQueueObject;

typedef struct BattleResultsAdvanceLevelUpQueueQueue {
    s16 busy_00[2];
    u8 pad_04[4];
    s8 shift_08;
    s8 slots_09[99];
    s8 current_6C[2];
} BattleResultsAdvanceLevelUpQueueQueue;

typedef struct BattleResultsAdvanceLevelUpQueueEntry {
    s16 side_00;
    s8 shown_02[2];
    s16 kind_04[2];
    s16 index_08[2];
    f32 value_0C[2];
} BattleResultsAdvanceLevelUpQueueEntry;

typedef struct BattleResultsAdvanceLevelUpQueueState {
    u8 pad_00[4];
    u32 phase_04;
    u8 pad_08[4];
    s32 count_0C;
    u8 pad_10[0x24];
    s8 levels_34[4];
    s8 pending_38[4];
    u8 pad_3C[0x14];
    BattleResultsAdvanceLevelUpQueueStats stats_50[4];
    u8 pad_80[0x2C8];
    f32 first_348[4];
    f32 second_358[4];
    u8 pad_368[8];
    BattleResultsAdvanceLevelUpQueueRecord records_370[21];
    u8 pad_568[0x18];
    BattleResultsAdvanceLevelUpQueueObject objects_580[0x16];
    BattleResultsAdvanceLevelUpQueueQueue queues_EC8[4];
    BattleResultsAdvanceLevelUpQueueEntry entries_1080[4];
} BattleResultsAdvanceLevelUpQueueState;

extern BattleResultsAdvanceLevelUpQueueState *battle_results_state;
extern const f32 lbl_80349778;
extern const f32 lbl_80349780;
extern const f32 lbl_803497A0;

extern void results_gauge_phases(s32 index);
extern void panel_record_start_two_axis(void *record, u16 duration, s16 target, f32 x, f32 y);
extern void panel_record_set_animation_state(void *record, u16 duration, u16 selector);

static inline void move_object(s32 index, f32 x, f32 y, f32 target_x, f32 target_y, u16 length,
                               u16 which)
{
    BattleResultsAdvanceLevelUpQueueObject *object;

    object = &battle_results_state->objects_580[index];
    object->x_04 = x;
    object->y_08 = y;
    panel_record_start_two_axis(object, length, -1, target_x, target_y);
    panel_record_set_animation_state(object, 0xF, which);
}

static inline void reset_record(BattleResultsAdvanceLevelUpQueueRecord *record, u32 value, u32 last)
{
    record->field_10 = 1;
    record->field_16 = 0;
    record->field_12 = 0;
    record->field_14 = 0;
    record->value_08 = value;
    record->value_04 = value;
    record->value_0C = last;
    record->flags_00 |= 2;
    record->flags_00 &= ~0x38;
}

static inline void push_level(s32 i, s16 slot, s32 member)
{
    s32 k;
    BattleResultsAdvanceLevelUpQueueEntry *entry;

    entry = &battle_results_state->entries_1080[i];
    entry->value_0C[entry->side_00] = battle_results_state->second_358[i];
    entry->side_00 ^= 1;
    entry->index_08[entry->side_00] = entry->side_00 == 0 ? slot + 12 : slot + 16;
    entry->kind_04[entry->side_00] = entry->side_00 == 0 ? slot : slot + 4;
    entry->value_0C[entry->side_00] = battle_results_state->first_348[i];
    entry->shown_02[0] = 1;
    reset_record(&battle_results_state->records_370[entry->index_08[entry->side_00]], 0xFF16C800,
                 0xFF160800);
    battle_results_state->queues_EC8[i].current_6C[battle_results_state->entries_1080[i].side_00] =
        battle_results_state->queues_EC8[i].slots_09[0];
    if (battle_results_state->queues_EC8[i].shift_08 != 0) {
        for (k = 0; k < 98; k++) {
            battle_results_state->queues_EC8[i].slots_09[k] = battle_results_state->queues_EC8[i].slots_09[k + 1];
            battle_results_state->queues_EC8[i].slots_09[k + 1] = 0;
        }
    } else {
        battle_results_state->queues_EC8[i].slots_09[0]++;
    }
    battle_results_state->queues_EC8[i].busy_00[battle_results_state->entries_1080[i].side_00] = 1;
    battle_results_state->levels_34[member]--;
    if (battle_results_state->phase_04 < 9) {
        if (battle_results_state->stats_50[i].bonus_01 < 99) {
            battle_results_state->stats_50[i].bonus_01++;
        } else {
            battle_results_state->queues_EC8[i].busy_00[0] = 0;
            battle_results_state->queues_EC8[i].busy_00[1] = 0;
            battle_results_state->levels_34[member] = 0;
        }
    }
}

void battle_results_advance_level_up_queue(void)
{
    s16 slot;
    s16 index;
    s32 i;

    for (i = 0; (slot = i) < battle_results_state->count_0C; i++) {
        if (battle_results_state->phase_04 >= 4) {
            results_gauge_phases(i);
        }
        if (battle_results_state->queues_EC8[i].busy_00[battle_results_state->entries_1080[i].side_00] != 0) {
            continue;
        }
        index = i;
        if (battle_results_state->levels_34[index] > 0) {
            push_level(i, slot, index);
        } else if (battle_results_state->pending_38[index] > 0) {
            switch (battle_results_state->pending_38[index]) {
            case 1:
                if (battle_results_state->entries_1080[i].shown_02[0] != 0) {
                    move_object(slot + 12, lbl_80349778, lbl_80349778, lbl_803497A0,
                                lbl_80349778, 8, 0);
                    move_object(slot + 16, lbl_80349778, lbl_80349778, lbl_803497A0,
                                lbl_80349778, 8, 0);
                }
                reset_record(&battle_results_state->records_370[i], 0x160800, 0x160800);
                battle_results_state->entries_1080[i].shown_02[0] = 0;
                break;
            case 2:
                if (battle_results_state->entries_1080[i].shown_02[0] != 0) {
                    move_object(slot + 12, lbl_80349778, lbl_80349778, lbl_80349780,
                                lbl_80349778, 6, slot);
                    move_object(slot + 16, lbl_80349778, lbl_80349778, lbl_80349780,
                                lbl_80349778, 6, slot);
                }
                reset_record(&battle_results_state->records_370[i], 0x160800, 0x160800);
                battle_results_state->entries_1080[i].shown_02[0] = 0;
                break;
            case 3:
                if (battle_results_state->entries_1080[i].shown_02[0] != 0) {
                    move_object(slot + 12, lbl_80349778, lbl_80349778, lbl_803497A0,
                                lbl_80349778, 8, 0x3C);
                    move_object(slot + 16, lbl_80349778, lbl_80349778, lbl_803497A0,
                                lbl_80349778, 8, 0x3C);
                }
                reset_record(&battle_results_state->records_370[i], 0x160800, 0x160800);
                battle_results_state->entries_1080[i].shown_02[0] = 0;
                break;
            }
            battle_results_state->pending_38[index] = 0;
        }
    }
}
