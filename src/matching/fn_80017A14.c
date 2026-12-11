typedef struct {
    unsigned char unk0;
    char pad1[0xeb];
    unsigned int unkEC;
    unsigned int unkF0;
} BattleActorClassifyStateRecordUnk;

extern int battle_slot_status_bits(unsigned char value, int mask);

/* Classifies an actor state record: 1 when +0xF0 has 0x800, 2 when the
   battle actor mask has 0x400 and +0xEC has 8, else 0. */
int battle_actor_classify_state_record(BattleActorClassifyStateRecordUnk *arg) {
    if (arg->unkF0 & 0x800) {
        return 1;
    }
    if (battle_slot_status_bits(arg->unk0, 0x400) && (arg->unkEC & 8)) {
        return 2;
    }
    return 0;
}
