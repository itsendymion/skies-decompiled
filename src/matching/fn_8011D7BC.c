typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct StreakQuadQueueLong {
    f32 value_00;
    f32 value_04;
    f32 value_08;
    f32 value_0C;
    f32 value_10;
    u32 value_14;
    f32 value_18;
    f32 value_1C;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    u32 value_2C;
    f32 value_30;
    f32 value_34;
    f32 value_38;
    f32 value_3C;
    f32 value_40;
    u32 value_44;
    f32 value_48;
    f32 value_4C;
    f32 value_50;
    f32 value_54;
    f32 value_58;
    u32 value_5C;
} StreakQuadQueueLong;

typedef struct StreakQuadQueueShort {
    f32 value_00;
    f32 value_04;
    f32 value_08;
    u32 value_0C;
    f32 value_10;
    f32 value_14;
    f32 value_18;
    u32 value_1C;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    u32 value_2C;
    f32 value_30;
    f32 value_34;
    f32 value_38;
    u32 value_3C;
} StreakQuadQueueShort;

typedef struct StreakQuadQueueEntry {
    StreakQuadQueueLong value;
    void *source_60;
} StreakQuadQueueEntry;

extern StreakQuadQueueEntry *streak_quads;
extern s32 streak_quad_count;
extern const f32 lbl_80349FC8;

void streak_quad_queue(void *source, void *owner) {
    StreakQuadQueueEntry *entry;

    if (streak_quad_count >= 0x14)
        return;

    entry = &streak_quads[streak_quad_count];
    if (owner != 0) {
        entry->value.value_00 = ((StreakQuadQueueLong *)source)->value_00;
        entry->value.value_04 = ((StreakQuadQueueLong *)source)->value_04;
        entry->value.value_08 = ((StreakQuadQueueLong *)source)->value_08;
        entry->value.value_0C = ((StreakQuadQueueLong *)source)->value_0C;
        entry->value.value_10 = ((StreakQuadQueueLong *)source)->value_10;
        entry->value.value_14 = ((StreakQuadQueueLong *)source)->value_14;
        entry->value.value_18 = ((StreakQuadQueueLong *)source)->value_18;
        entry->value.value_1C = ((StreakQuadQueueLong *)source)->value_1C;
        entry->value.value_20 = ((StreakQuadQueueLong *)source)->value_20;
        entry->value.value_24 = ((StreakQuadQueueLong *)source)->value_24;
        entry->value.value_28 = ((StreakQuadQueueLong *)source)->value_28;
        entry->value.value_2C = ((StreakQuadQueueLong *)source)->value_2C;
        entry->value.value_30 = ((StreakQuadQueueLong *)source)->value_30;
        entry->value.value_34 = ((StreakQuadQueueLong *)source)->value_34;
        entry->value.value_38 = ((StreakQuadQueueLong *)source)->value_38;
        entry->value.value_3C = ((StreakQuadQueueLong *)source)->value_3C;
        entry->value.value_40 = ((StreakQuadQueueLong *)source)->value_40;
        entry->value.value_44 = ((StreakQuadQueueLong *)source)->value_44;
        entry->value.value_48 = ((StreakQuadQueueLong *)source)->value_48;
        entry->value.value_4C = ((StreakQuadQueueLong *)source)->value_4C;
        entry->value.value_50 = ((StreakQuadQueueLong *)source)->value_50;
        entry->value.value_54 = ((StreakQuadQueueLong *)source)->value_54;
        entry->value.value_58 = ((StreakQuadQueueLong *)source)->value_58;
        entry->value.value_5C = ((StreakQuadQueueLong *)source)->value_5C;
    } else {
        entry->value.value_00 = ((StreakQuadQueueShort *)source)->value_00;
        entry->value.value_04 = ((StreakQuadQueueShort *)source)->value_04;
        entry->value.value_08 = ((StreakQuadQueueShort *)source)->value_08;
        entry->value.value_0C = lbl_80349FC8;
        entry->value.value_10 = lbl_80349FC8;
        entry->value.value_14 = ((StreakQuadQueueShort *)source)->value_0C;
        entry->value.value_18 = ((StreakQuadQueueShort *)source)->value_10;
        entry->value.value_1C = ((StreakQuadQueueShort *)source)->value_14;
        entry->value.value_20 = ((StreakQuadQueueShort *)source)->value_18;
        entry->value.value_24 = lbl_80349FC8;
        entry->value.value_28 = lbl_80349FC8;
        entry->value.value_2C = ((StreakQuadQueueShort *)source)->value_1C;
        entry->value.value_30 = ((StreakQuadQueueShort *)source)->value_20;
        entry->value.value_34 = ((StreakQuadQueueShort *)source)->value_24;
        entry->value.value_38 = ((StreakQuadQueueShort *)source)->value_28;
        entry->value.value_3C = lbl_80349FC8;
        entry->value.value_40 = lbl_80349FC8;
        entry->value.value_44 = ((StreakQuadQueueShort *)source)->value_2C;
        entry->value.value_48 = ((StreakQuadQueueShort *)source)->value_30;
        entry->value.value_4C = ((StreakQuadQueueShort *)source)->value_34;
        entry->value.value_50 = ((StreakQuadQueueShort *)source)->value_38;
        entry->value.value_54 = lbl_80349FC8;
        entry->value.value_58 = lbl_80349FC8;
        entry->value.value_5C = ((StreakQuadQueueShort *)source)->value_3C;
    }
    entry->source_60 = owner;
    streak_quad_count++;
}
