typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattlePartyCharacterFrameTaskTask BattlePartyCharacterFrameTaskTask;
typedef struct BattlePartyCharacterFrameTaskOwner BattlePartyCharacterFrameTaskOwner;
typedef struct BattlePartyCharacterFrameTaskState BattlePartyCharacterFrameTaskState;
typedef struct BattlePartyCharacterFrameTaskHolder BattlePartyCharacterFrameTaskHolder;

struct BattlePartyCharacterFrameTaskState {
    s8 slot_00;
    u8 pad_01[5];
    s16 mode_06;
    u8 pad_08[0xA];
    s16 field_12;
    u8 pad_14[8];
    s16 field_1C;
    u8 pad_1E[0xC2];
    void (*callback_E0)(BattlePartyCharacterFrameTaskTask *task);
    s16 field_E4;
    u8 pad_E6[2];
    s16 field_E8;
    u8 pad_EA[2];
    u32 flags_EC;
    u8 pad_F0[0x44];
    s32 field_134;
    u8 pad_138[0x1C];
    void *records_154;
    void *records_158;
    u8 pad_15C[0x80];
    u32 field_1DC;
};

struct BattlePartyCharacterFrameTaskHolder {
    u8 pad_00[0x2C];
    void *source_2C;
};

struct BattlePartyCharacterFrameTaskOwner {
    u8 pad_00[0x10];
    BattlePartyCharacterFrameTaskHolder *holder_10;
    u8 pad_14[8];
    f32 x_1C;
    u8 pad_20[4];
    f32 y_24;
    u8 pad_28[0x24];
    BattlePartyCharacterFrameTaskState *state_4C;
};

struct BattlePartyCharacterFrameTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattlePartyCharacterFrameTaskOwner *owner_24;
};

extern BattlePartyCharacterFrameTaskTask *battle_character_tasks[14];
extern const f32 lbl_803482DC;
extern const f32 lbl_803482E8;
extern const f32 lbl_803482EC;

extern void ninja_records_allocate_from_object(void *source, void **records_out);
extern s16 battle_actor_find_record_with_callback(BattlePartyCharacterFrameTaskOwner *owner, s16 mode, s16 value, s8 flag);
extern s32 battle_actor_resolve_mode_change(BattlePartyCharacterFrameTaskTask *task);
extern void battle_character_remove_from_registry(void *object);
extern void arena_free_list0_clone(void *value);

/* Index of the task's slot, or of the first free slot, in the task table. */
static inline s8 find_slot(BattlePartyCharacterFrameTaskTask *task, s8 *index)
{
    BattlePartyCharacterFrameTaskTask **walker = battle_character_tasks + *index;

    for (; *index < 14; ++walker, ++*index) {
        if (*walker == task) {
            return *index;
        }
        if (*walker == 0) {
            return *index;
        }
    }
    return *index;
}

/* Enter the placement state and return the reloaded owner. */
static inline BattlePartyCharacterFrameTaskOwner *prepare_slot(BattlePartyCharacterFrameTaskTask *task, s8 *index)
{
    BattlePartyCharacterFrameTaskOwner *current;
    BattlePartyCharacterFrameTaskState *place;

    *index = 0;
    task->state_19 = 1;
    current = task->owner_24;
    place = current->state_4C;
    if (place->field_1DC == 0) {
        *index = find_slot(task, index);
        if (place->slot_00 != *index && place->slot_00 < 12) {
            place->slot_00 = *index;
        }
    }
    return current;
}

void battle_party_character_frame_task(BattlePartyCharacterFrameTaskTask *task)
{
    BattlePartyCharacterFrameTaskOwner *owner = task->owner_24;
    BattlePartyCharacterFrameTaskState *state = owner->state_4C;
    s8 i;
    s8 column;
    s8 row;
    s16 result;
    BattlePartyCharacterFrameTaskOwner *current;
    BattlePartyCharacterFrameTaskState *fresh;

    switch (task->state_19) {
    case 0:
        current = prepare_slot(task, &i);
        row = i / 3;
        column = i % 3;
        current->x_1C = lbl_803482E8 * (lbl_803482DC * (f32)column);
        current->y_24 = lbl_803482E8 * (lbl_803482DC * (f32)row);
        current->x_1C -= lbl_803482EC;
        current->y_24 -= lbl_803482EC;
        ninja_records_allocate_from_object(owner->holder_10->source_2C, &state->records_154);
        ninja_records_allocate_from_object(owner->holder_10->source_2C, &state->records_158);
        state->mode_06 = 1;
        fresh = owner->state_4C;
        result = battle_actor_find_record_with_callback(owner, fresh->mode_06, 0, 0);
        if (result >= 0) {
            fresh->field_1C = fresh->mode_06;
            fresh->field_12 = 0;
            fresh->field_E8 = fresh->field_E4;
            fresh->field_E4 = result;
            fresh->field_134 = 0;
        }
        state->field_134 = 0;
        break;
    case 1:
        battle_actor_resolve_mode_change(task);
        state->callback_E0(task);
        if ((state->flags_EC & 0x00400000) != 0) {
            task->state_19 = 2;
        }
        break;
    case 2:
        battle_character_remove_from_registry(task);
        arena_free_list0_clone(state);
        task->flags_18 |= 0x40;
        break;
    }
}
