typedef unsigned int u32;
typedef unsigned char u8;

typedef struct BattleAiActorStatus200Record {
    u8 pad0[0x1C];
    u32 flags;
} BattleAiActorStatus200Record;

/* AI condition (ai_tests[16]): the acting record has status bit 0x200. */
u32 battle_ai_actor_status_200(void* unused, BattleAiActorStatus200Record* record) {
    return (record->flags >> 9) & 1;
}
