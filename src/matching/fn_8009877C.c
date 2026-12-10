typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8009877CSourceRecord {
    f32 values[6];
} Fn8009877CSourceRecord;

typedef struct Fn8009877CSourceHeader {
    u8 *data;
    s16 count;
    u16 pad_06;
    Fn8009877CSourceRecord records[];
} Fn8009877CSourceHeader;

typedef struct Fn8009877CSourceContainer {
    Fn8009877CSourceHeader *header;
} Fn8009877CSourceContainer;

typedef struct Fn8009877CRecord {
    u16 state_00;
    u8 pad_02[0x06];
    u8 *source_08;
    u8 pad_0C[0x80];
    f32 value_8C;
    f32 value_90;
    f32 value_94;
    f32 value_98;
    f32 value_9C;
    f32 value_A0;
    u8 pad_A4[0x10];
} Fn8009877CRecord;

typedef struct Fn8009877CContext {
    u8 pad_00[0x08];
    Fn8009877CSourceContainer *source_08;
    u8 pad_0C[0xBB10 - 0x0C];
    void *argument_BB10;
    s32 count_BB14;
    Fn8009877CRecord *records_BB18;
} Fn8009877CContext;

extern Fn8009877CRecord *effect_transition_next_vertex_record;
extern void *memset(void *destination, int value, u32 size);
extern void fn_80232E94(void *address, u32 size);

s32 effect_vertex_records_build(Fn8009877CContext *context, void *argument) {
    Fn8009877CRecord *record = effect_transition_next_vertex_record;
    Fn8009877CSourceHeader *source;
    s32 count;
    Fn8009877CSourceRecord *source_record;
    s32 index = 0;

    context->argument_BB10 = argument;
    source = context->source_08->header;
    count = source->count;
    source_record = source->records;

    while (index < count) {
        memset(record, 0, sizeof(*record));
        record->state_00 = 1;
        record->source_08 = (u8 *)source_record;
        record->value_8C = source_record->values[0];
        record->value_90 = source_record->values[1];
        record->value_94 = source_record->values[2];
        record->value_98 = source_record->values[3];
        record->value_9C = source_record->values[4];
        record->value_A0 = source_record->values[5];
        fn_80232E94(record, sizeof(*record));
        index++;
        record++;
        source_record++;
    }

    context->count_BB14 = count;
    context->records_BB18 = effect_transition_next_vertex_record;
    effect_transition_next_vertex_record = record;
    return count;
}
