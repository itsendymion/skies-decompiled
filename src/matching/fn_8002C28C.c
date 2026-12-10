typedef struct {
    char pad0[0x1c];
    unsigned int flags;
} Fn8002C28CRecord;

extern Fn8002C28CRecord* battle_members[];

void battle_effect_set_status_400000(void* arg0, short index) {
    battle_members[index]->flags |= 0x00400000U;
}
