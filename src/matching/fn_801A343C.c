typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SourceState {
    u8 pad_00;
    u8 extended;
    u8 pad_02[2];
    u8 mode;
    u8 pad_05[0xD];
    u16 value_12;
    u32 field_14;
    u8 pad_18[0x238];
    void *field_250;
} SourceState;

typedef struct NewState {
    u8 pad_00[0xC];
    u32 field_0C;
    u32 mode_10;
    u8 pad_14;
    u8 index_15;
    u16 field_16;
    u16 field_18;
} NewState;

typedef struct SourceObject {
    u8 pad_00[0x24];
    SourceState *state;
} SourceObject;

typedef struct NewObject {
    u8 pad_00[0x24];
    NewState *state;
    void *field_28;
} NewObject;

extern void memory_card_scan_slot(void);
extern NewObject *task_create_after_parent(SourceObject *owner, void (*callback)(void));
extern void *arena_allocate_tracked(int size);

NewObject *memory_card_create_scan_task(SourceObject *owner) {
    NewObject *object;

    object = task_create_after_parent(owner, memory_card_scan_slot);
    object->state = arena_allocate_tracked(0x24);
    object->field_28 = 0;

    object->state->mode_10 = owner->state->mode;
    object->state->index_15 = 7;
    owner->state->value_12 = 7;
    object->state->field_0C = 0;
    owner->state->field_14 = 0;
    owner->state->field_250 = 0;
    object->state->field_16 = 0;

    if (owner->state->extended == 0) {
        object->state->field_18 = object->state->index_15 + 1;
    } else {
        object->state->field_18 = object->state->index_15 + 3;
    }
    return object;
}
