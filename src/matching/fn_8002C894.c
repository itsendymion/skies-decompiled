typedef signed short s16;
typedef signed int s32;

typedef struct Fn8002C894Record {
    char pad_0[0x1C];
    s32 flags_1C;
    char pad_20[0x20];
    s16 values_40[16];
} Fn8002C894Record;

extern Fn8002C894Record *battle_members[];

void battle_effect_set_status_40(void *unused, s16 index) {
    Fn8002C894Record *record = battle_members[index];
    int i;

    (void)unused;
    record->flags_1C |= 0x40;
    for (i = 0; i < 16; i++) {
        record->values_40[i] = 0;
    }
}
