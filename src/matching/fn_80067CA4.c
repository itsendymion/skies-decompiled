typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn80067CA4Record {
    u8 pad_00[4];
    s16 kind_04;
    u8 pad_06[0x0A];
    f32 value_10;
    f32 value_14;
} Fn80067CA4Record;

typedef struct Fn80067CA4Data {
    u8 words_00[0x4C];
} Fn80067CA4Data;

typedef struct Fn80067CA4Source {
    u8 pad_00[4];
    Fn80067CA4Data *data_04;
} Fn80067CA4Source;

typedef struct Fn80067CA4Context {
    u8 pad_00[4];
    Fn80067CA4Source *source_04;
    u8 pad_08[4];
    Fn80067CA4Record *records_0C;
} Fn80067CA4Context;

typedef struct Fn80067CA4State {
    s8 slot_00;
    u8 pad_01;
    s16 counter_02;
    u8 pad_04[0xD8];
    Fn80067CA4Record *records_DC;
    u8 pad_E0[0x48];
    f32 value_128;
    f32 value_12C;
} Fn80067CA4State;

typedef struct Fn80067CA4Inner {
    Fn80067CA4Data data_00;
    Fn80067CA4State *state_4C;
} Fn80067CA4Inner;

typedef struct Fn80067CA4Object {
    u8 pad_00[0x24];
    Fn80067CA4Inner *inner_24;
} Fn80067CA4Object;

extern void *task_layer4;
extern void *lbl_80347394;
extern Fn80067CA4Object *battle_character_tasks[12];
extern void (*effect_character_kind_callbacks[])(void *);

extern s16 battle_record_table_first_type0(Fn80067CA4Record *records);
extern Fn80067CA4Object *task_set_task(void *pool, void (*callback)(void *));
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);

void battle_effect_character_create(Fn80067CA4Context *context)
{
    Fn80067CA4Record *records;
    Fn80067CA4Object *object;
    Fn80067CA4Inner *inner;
    Fn80067CA4Source *source;
    Fn80067CA4State *state;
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
    if (lbl_80347394 == 0) {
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
