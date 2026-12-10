typedef struct {
    char pad0[0x14];
    int value;
} Fn8002C4A0Record;

typedef struct {
    char pad0[0x24];
    void* sub;
} Fn8002C4A0Entry;

typedef struct {
    char pad0[0x46];
    short timer;
} Fn8002C4A0Sub;

extern Fn8002C4A0Entry* battle_piece_tasks[];
extern Fn8002C4A0Record* battle_members[];

extern void battle_member_retire_defeated(short index);
extern void battle_effect_damage_member(void* arg0, short index);

void battle_effect_damage_then_defeat(void* arg0, short index) {
    Fn8002C4A0Record* record;

    record = battle_members[index];
    battle_effect_damage_member(arg0, index);

    if (((Fn8002C4A0Sub*)battle_piece_tasks[index]->sub)->timer != -1) {
        record->value = 0;
        battle_member_retire_defeated(index);
    }
}
