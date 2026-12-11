typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattlePartyStartTurnPosesActor {
    s8 state_00;
    u8 pad_01[3];
    s8 state_04;
    u8 pad_05[0xE7];
    s32 flags_EC;
    s32 flags_F0;
} BattlePartyStartTurnPosesActor;

typedef struct BattlePartyStartTurnPosesInner {
    u8 pad_00[0x10];
    char *path_10;
    u8 pad_14[0x38];
    BattlePartyStartTurnPosesActor *actor_4C;
} BattlePartyStartTurnPosesInner;

typedef struct BattlePartyStartTurnPosesEntry {
    u8 pad_00[0x24];
    BattlePartyStartTurnPosesInner *inner_24;
} BattlePartyStartTurnPosesEntry;

typedef struct BattlePartyStartTurnPosesRecord {
    u8 pad_00[0x14];
    s32 value_14;
    s32 value_18;
    u32 flags_1C;
} BattlePartyStartTurnPosesRecord;

extern BattlePartyStartTurnPosesEntry *battle_character_tasks[12];
extern BattlePartyStartTurnPosesRecord *battle_members[];

extern s8 battle_name_classify_six_pairs(char *name);
extern BattlePartyStartTurnPosesEntry *battle_character_find_by_id_or_first(s8 index);
extern void battle_character_switch_event_by_id(s8 index, s16 event, s8 argument);

static inline s8 find_slot(s8 position) {
    s8 i;

    for (i = 0; i < 12; i++) {
        BattlePartyStartTurnPosesEntry *entry = battle_character_tasks[i];

        if (entry != 0) {
            BattlePartyStartTurnPosesInner *inner = entry->inner_24;

            if (position == battle_name_classify_six_pairs(inner->path_10 + 0xC)) {
                return inner->actor_4C->state_00;
            }
        }
    }
    return -1;
}

static inline s32 slot_flags(s8 slot, s32 mask) {
    if (slot < 12) {
        return battle_members[slot]->flags_1C & mask;
    }
    return 0;
}

static inline s32 no_slot_flagged(void) {
    s8 position;
    s8 slot;

    for (position = 0; position < 6; position++) {
        slot = find_slot(position);
        if (slot >= 0 && slot_flags(slot, 0xCD80) != 0) {
            return 0;
        }
    }
    return 1;
}

void battle_party_start_turn_poses(s8 selected) {
    s8 position;
    s8 slot;
    s32 all_clear = no_slot_flagged();

    for (position = 0; position < 6; position++) {
        BattlePartyStartTurnPosesActor *actor;
        s8 kind;

        slot = find_slot(position);
        if (slot < 0) {
            continue;
        }
        actor = battle_character_find_by_id_or_first(slot)->inner_24->actor_4C;
        actor->state_04 = actor->state_00;
        if (slot != selected) {
            actor->flags_F0 |= 0x8000;
        } else {
            actor->flags_F0 |= 0x20;
        }
        if (actor->flags_EC & 0x100) {
            battle_character_switch_event_by_id(slot, 0xF, slot);
        } else {
            if (all_clear) {
                if ((f32)(s16)battle_members[slot]->value_14 / (f32)(s16)battle_members[slot]->value_18 >= 0.75f) {
                    kind = 1;
                } else {
                    kind = 0;
                }
            } else {
                if (slot_flags(slot, 0x8000) != 0) {
                    kind = 2;
                } else {
                    kind = 0;
                }
            }
            battle_character_switch_event_by_id(slot, kind + 0x1A, slot);
        }
    }
}
