typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActionCollectCandidatesFlags {
    u8 pad0[0x50];
    u32 flags;
} BattleActionCollectCandidatesFlags;

typedef struct BattleActionCollectCandidatesInner {
    u8 pad0[0x30];
    void* field_30;
} BattleActionCollectCandidatesInner;

typedef struct BattleActionCollectCandidatesState {
    u8 pad0[0x10];
    BattleActionCollectCandidatesInner* field_10;
    u8 pad14[0x38];
    BattleActionCollectCandidatesFlags* field_4C;
} BattleActionCollectCandidatesState;

typedef struct BattleActionCollectCandidatesOwner {
    u8 pad0[0x24];
    BattleActionCollectCandidatesState* state;
} BattleActionCollectCandidatesOwner;

typedef struct BattleActionCollectCandidatesEntry {
    int key;
    void* link;
    u8 pad8[0x10];
    int sentinel;
} BattleActionCollectCandidatesEntry;

extern void* battle_state[];

extern int battle_actor_route_result_flags(BattleActionCollectCandidatesOwner* owner, BattleActionCollectCandidatesInner* inner);
extern int battle_character_action_archive_exists(BattleActionCollectCandidatesOwner* owner, s16 arg1, s16 arg2);
extern int battle_actor_route_available(s16 arg0, s16 arg1, BattleActionCollectCandidatesOwner* owner);
extern void battle_start_character_archive_loader(BattleActionCollectCandidatesOwner* owner, s16 arg1, s16 arg2);
extern void battle_resource_register_models(BattleActionCollectCandidatesEntry* entries, s16 arg1, s16 arg2, void* table);

/* Rebuilds the candidate record list for (arg2, arg3) from the owner's
   and global descriptor tables. Returns 1 only when records exist, the
   state check passes and battle_character_action_archive_exists declines; otherwise returns 0. */
int battle_action_collect_candidates(BattleActionCollectCandidatesOwner* owner, BattleActionCollectCandidatesEntry* entries, s16 arg2, s16 arg3) {
    BattleActionCollectCandidatesState* state = owner->state;
    BattleActionCollectCandidatesInner* inner = state->field_10;
    void* table = inner->field_30;
    BattleActionCollectCandidatesFlags* flags = state->field_4C;
    int has_state;
    s16 count = 0;
    BattleActionCollectCandidatesEntry* entry;

    entries->key = -1;
    has_state = battle_actor_route_result_flags(owner, inner);

    if (has_state == 0) {
        /* Flag 0x800000 is set while battle_actor_route_result_flags fails. */
        flags->flags |= 0x800000;
    } else {
        flags->flags &= ~0x800000;
    }

    battle_resource_register_models(entries, arg2, arg3, table);

    switch (arg2) {
    case 0x1D:
        /* Kind 0x1D also collects value + 300. */
        battle_resource_register_models(entries, arg2, (s16)(arg3 + 0x12C), table);
        break;
    }

    if (has_state != 0) {
        battle_resource_register_models(entries, arg2, arg3, battle_state[4]);
    }

    if (has_state != 0) {
        battle_resource_register_models(entries, arg2, arg3, battle_state[3]);
        battle_resource_register_models(entries, arg2, (s16)(arg3 + 0x64), battle_state[3]);
    }

    if (battle_actor_route_available(arg2, arg3, owner) != 0) {
        battle_resource_register_models(entries, 0x15, -1, battle_state[4]);
    }

    entry = entries;
    while (entry->key > 0) {
        count++;
        entry++;
    }

    if (count == 0) {
        return 0;
    }

    if (has_state == 0) {
        return 0;
    }

    has_state = battle_character_action_archive_exists(owner, arg2, arg3);
    if (has_state != 0) {
        battle_start_character_archive_loader(owner, arg2, arg3);
    }

    if (has_state != 0) {
        entry = entries;
        while (entry->key > 0) {
            /* Marks each record with its own +0x4 address. */
            entry->link = &entry->link;
            entry++;
        }
        return 0;
    }

    return 1;
}
