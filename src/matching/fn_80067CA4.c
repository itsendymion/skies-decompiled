typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct BattleEffectCharacterCreateRecord {
    u8 pad_00[4];
    s16 kind_04;
    u8 pad_06[0x0A];
    f32 value_10;
    f32 value_14;
} BattleEffectCharacterCreateRecord;

typedef struct BattleEffectCharacterCreateData {
    u8 words_00[0x4C];
} BattleEffectCharacterCreateData;

typedef struct BattleEffectCharacterCreateSource {
    u8 pad_00[4];
    BattleEffectCharacterCreateData *data_04;
} BattleEffectCharacterCreateSource;

typedef struct BattleEffectCharacterCreateContext {
    u8 pad_00[4];
    BattleEffectCharacterCreateSource *source_04;
    u8 pad_08[4];
    BattleEffectCharacterCreateRecord *records_0C;
} BattleEffectCharacterCreateContext;

typedef struct BattleEffectCharacterCreateState {
    s8 slot_00;
    u8 pad_01;
    s16 counter_02;
    u8 pad_04[0xD8];
    BattleEffectCharacterCreateRecord *records_DC;
    u8 pad_E0[0x48];
    f32 value_128;
    f32 value_12C;
} BattleEffectCharacterCreateState;

typedef struct BattleEffectCharacterCreateInner {
    BattleEffectCharacterCreateData data_00;
    BattleEffectCharacterCreateState *state_4C;
} BattleEffectCharacterCreateInner;

typedef struct BattleEffectCharacterCreateObject {
    u8 pad_00[0x24];
    BattleEffectCharacterCreateInner *inner_24;
} BattleEffectCharacterCreateObject;

extern void *task_layer4;
extern void *battle_debug_root;
extern BattleEffectCharacterCreateObject *battle_character_tasks[12];
extern void (*effect_character_kind_callbacks[])(void *);

extern s16 battle_record_table_first_type0(BattleEffectCharacterCreateRecord *records);
extern BattleEffectCharacterCreateObject *task_set_task(void *pool, void (*callback)(void *));
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);

void battle_effect_character_create(BattleEffectCharacterCreateContext *context)
{
    BattleEffectCharacterCreateRecord *records;
    BattleEffectCharacterCreateObject *object;
    BattleEffectCharacterCreateInner *inner;
    BattleEffectCharacterCreateSource *source;
    BattleEffectCharacterCreateState *state;
    s16 index;
    s8 i;

    records = context->records_0C;
    source = context->source_04;
    index = battle_record_table_first_type0(records);
    while (index < 0) {
    }
    object = task_set_task(task_layer4, effect_character_kind_callbacks[records[index].kind_04]);
    arena_allocate_filled(&object->inner_24, 0x58, 0);
    inner = object->inner_24;
    inner->data_00 = *source->data_04;
    arena_allocate_filled(&inner->state_4C, 0x29C, 0);
    state = inner->state_4C;
    state->records_DC = records;
    state->value_128 = records[index].value_14;
    state->value_12C = records[index].value_10;
    if (battle_debug_root == 0) {
        battle_character_tasks[12] = object;
        state->slot_00 = 12;
        state->counter_02 = 0;
    } else {
        for (i = 0; i < 12; i++) {
            if (battle_character_tasks[i] == 0) {
                battle_character_tasks[i] = object;
                state->slot_00 = i;
                state->counter_02 = 0;
                break;
            }
        }
    }
}
