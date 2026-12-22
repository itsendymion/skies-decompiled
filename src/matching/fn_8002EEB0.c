typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActorReadActionFlagsInner {
    unsigned char pad00[0x32];
    s16 value32;
    unsigned char pad34[0x1DC - 0x34];
    void *field1DC;
} BattleActorReadActionFlagsInner;

typedef struct BattleActorReadActionFlagsMiddle {
    unsigned char pad00[0x3C];
    u32 flags3C;
    unsigned char pad40[0x4C - 0x40];
    BattleActorReadActionFlagsInner *inner4C;
} BattleActorReadActionFlagsMiddle;

typedef struct BattleActorReadActionFlagsRoot {
    unsigned char pad00[0x24];
    BattleActorReadActionFlagsMiddle *middle24;
} BattleActorReadActionFlagsRoot;

extern BattleActorReadActionFlagsRoot *battle_debug_root;
extern int battle_id_in_listed_groups(s16 value);

int battle_actor_read_action_flags(BattleActorReadActionFlagsRoot *root) {
    BattleActorReadActionFlagsInner *inner = root->middle24->inner4C;

    if (inner->field1DC != 0) {
        return battle_id_in_listed_groups(inner->value32);
    }
    return (battle_debug_root->middle24->flags3C >> 10) & 1;
}
