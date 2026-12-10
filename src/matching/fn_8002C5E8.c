typedef struct {
    char pad[0x1c];
    unsigned int flags;
} Obj8002C5E8;

extern Obj8002C5E8* battle_members[];

void battle_effect_set_status_10_and_4(void* unused, short index) {
    (void)unused;

    battle_members[index]->flags |= 0x10;
    battle_members[index]->flags |= 0x4;
}
