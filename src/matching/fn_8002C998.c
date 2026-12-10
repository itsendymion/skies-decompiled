typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8002C998Record {
    char pad_00[0x8];
    s16 value_08;
    s16 delta_0A;
    char pad_0C[0x10];
    u32 flags_1C;
} Fn8002C998Record;

extern Fn8002C998Record *battle_members[];

void battle_effect_fill_value_set_status_3(void *context, s16 index) {
    Fn8002C998Record *record;

    (void)context;
    record = battle_members[index];
    record->flags_1C |= 2;
    record->flags_1C |= 1;
    record->delta_0A = 100 - record->value_08;
    record->value_08 = 100;
}
