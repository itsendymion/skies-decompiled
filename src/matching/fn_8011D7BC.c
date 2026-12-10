typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8011D7BCLong {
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
} Fn8011D7BCLong;

typedef struct Fn8011D7BCShort {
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
} Fn8011D7BCShort;

typedef struct Fn8011D7BCEntry {
    Fn8011D7BCLong value;
    void *source_60;
} Fn8011D7BCEntry;

extern Fn8011D7BCEntry *streak_quads;
extern s32 streak_quad_count;
extern const f32 lbl_80349FC8;

void streak_quad_queue(void *source, void *owner) {
    Fn8011D7BCEntry *entry;

    if (streak_quad_count >= 0x14)
        return;

    entry = &streak_quads[streak_quad_count];
    if (owner != 0) {
        entry->value.value_00 = ((Fn8011D7BCLong *)source)->value_00;
        entry->value.value_04 = ((Fn8011D7BCLong *)source)->value_04;
        entry->value.value_08 = ((Fn8011D7BCLong *)source)->value_08;
        entry->value.value_0C = ((Fn8011D7BCLong *)source)->value_0C;
        entry->value.value_10 = ((Fn8011D7BCLong *)source)->value_10;
        entry->value.value_14 = ((Fn8011D7BCLong *)source)->value_14;
        entry->value.value_18 = ((Fn8011D7BCLong *)source)->value_18;
        entry->value.value_1C = ((Fn8011D7BCLong *)source)->value_1C;
        entry->value.value_20 = ((Fn8011D7BCLong *)source)->value_20;
        entry->value.value_24 = ((Fn8011D7BCLong *)source)->value_24;
        entry->value.value_28 = ((Fn8011D7BCLong *)source)->value_28;
        entry->value.value_2C = ((Fn8011D7BCLong *)source)->value_2C;
        entry->value.value_30 = ((Fn8011D7BCLong *)source)->value_30;
        entry->value.value_34 = ((Fn8011D7BCLong *)source)->value_34;
        entry->value.value_38 = ((Fn8011D7BCLong *)source)->value_38;
        entry->value.value_3C = ((Fn8011D7BCLong *)source)->value_3C;
        entry->value.value_40 = ((Fn8011D7BCLong *)source)->value_40;
        entry->value.value_44 = ((Fn8011D7BCLong *)source)->value_44;
        entry->value.value_48 = ((Fn8011D7BCLong *)source)->value_48;
        entry->value.value_4C = ((Fn8011D7BCLong *)source)->value_4C;
        entry->value.value_50 = ((Fn8011D7BCLong *)source)->value_50;
        entry->value.value_54 = ((Fn8011D7BCLong *)source)->value_54;
        entry->value.value_58 = ((Fn8011D7BCLong *)source)->value_58;
        entry->value.value_5C = ((Fn8011D7BCLong *)source)->value_5C;
    } else {
        entry->value.value_00 = ((Fn8011D7BCShort *)source)->value_00;
        entry->value.value_04 = ((Fn8011D7BCShort *)source)->value_04;
        entry->value.value_08 = ((Fn8011D7BCShort *)source)->value_08;
        entry->value.value_0C = lbl_80349FC8;
        entry->value.value_10 = lbl_80349FC8;
        entry->value.value_14 = ((Fn8011D7BCShort *)source)->value_0C;
        entry->value.value_18 = ((Fn8011D7BCShort *)source)->value_10;
        entry->value.value_1C = ((Fn8011D7BCShort *)source)->value_14;
        entry->value.value_20 = ((Fn8011D7BCShort *)source)->value_18;
        entry->value.value_24 = lbl_80349FC8;
        entry->value.value_28 = lbl_80349FC8;
        entry->value.value_2C = ((Fn8011D7BCShort *)source)->value_1C;
        entry->value.value_30 = ((Fn8011D7BCShort *)source)->value_20;
        entry->value.value_34 = ((Fn8011D7BCShort *)source)->value_24;
        entry->value.value_38 = ((Fn8011D7BCShort *)source)->value_28;
        entry->value.value_3C = lbl_80349FC8;
        entry->value.value_40 = lbl_80349FC8;
        entry->value.value_44 = ((Fn8011D7BCShort *)source)->value_2C;
        entry->value.value_48 = ((Fn8011D7BCShort *)source)->value_30;
        entry->value.value_4C = ((Fn8011D7BCShort *)source)->value_34;
        entry->value.value_50 = ((Fn8011D7BCShort *)source)->value_38;
        entry->value.value_54 = lbl_80349FC8;
        entry->value.value_58 = lbl_80349FC8;
        entry->value.value_5C = ((Fn8011D7BCShort *)source)->value_3C;
    }
    entry->source_60 = owner;
    streak_quad_count++;
}
