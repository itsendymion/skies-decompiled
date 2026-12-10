typedef signed short s16;
typedef unsigned int u32;

typedef struct PlayerRecord {
    u32 pad_00[7];
    u32 flags_1C;
} PlayerRecord;

extern PlayerRecord* battle_members[];

void battle_effect_set_status_10(void* context, s16 index) {
    (void)context;
    battle_members[index]->flags_1C |= 0x10;
}
