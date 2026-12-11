typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct EffectBatchRecentreRecord {
    f32 values[6];
} EffectBatchRecentreRecord;
typedef struct EffectBatchRecentreContext {
    u8 pad_000[0x15C];
    EffectBatchRecentreRecord *records_15C;
    u8 pad_160[0x18];
    f32 average_178;
    f32 average_17C;
} EffectBatchRecentreContext;

extern s16 strip_chunk_length;
extern const f32 lbl_80348BF0;

void effect_batch_recentre(EffectBatchRecentreContext *context) {
    f32 sum_x;
    f32 sum_y;
    f32 average_x;
    f32 average_y;
    s32 count;
    EffectBatchRecentreRecord *base;
    EffectBatchRecentreRecord *record;
    s32 remaining;
    s32 index;

    sum_y = (sum_x = lbl_80348BF0);
    count = strip_chunk_length;
    base = context->records_15C;
    record = base;
    remaining = count;
    while (remaining > 0) {
        sum_x += record->values[0];
        sum_y += record->values[1];
        record++;
        remaining--;
    }

    average_x = sum_x / count;
    average_y = sum_y / count;

    record = base;
    for (index = 0; index < strip_chunk_length; index++) {
        record->values[0] -= average_x;
        record->values[1] -= average_y;
        record++;
    }

    context->average_178 = average_x;
    context->average_17C = average_y;
}
