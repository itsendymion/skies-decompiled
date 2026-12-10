typedef struct {
    char pad0[0x1c];
    unsigned int flags;
} Fn8002C41CRecord;

typedef struct {
    char pad0[0x24];
    void* sub;
} Fn8002C41CEntry;

typedef struct {
    char pad0[0x46];
    short timer;
} Fn8002C41CSub;

extern Fn8002C41CEntry* battle_piece_tasks[];
extern Fn8002C41CRecord* battle_members[];

extern void battle_effect_damage_member(void* arg0, short index);

void battle_effect_damage_and_set_status_400(void* arg0, short index) {
    Fn8002C41CRecord* record;

    record = battle_members[index];
    battle_effect_damage_member(arg0, index);

    if (((Fn8002C41CSub*)battle_piece_tasks[index]->sub)->timer != -1) {
        record->flags |= 0x400;
        record->flags &= ~1U;
        record->flags &= ~0x1000U;
    }
}
