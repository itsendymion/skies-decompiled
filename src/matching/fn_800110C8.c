typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorsClearHiddenFlagEntry {
    u8 pad_00[0x24];
    void* field_24;
} BattleActorsClearHiddenFlagEntry;

typedef struct BattleActorsClearHiddenFlagLink {
    u8 pad_00[0x4C];
    void* field_4C;
} BattleActorsClearHiddenFlagLink;

typedef struct BattleActorsClearHiddenFlagObject {
    u8 pad_00[0xF0];
    u32 flags_F0;
} BattleActorsClearHiddenFlagObject;

extern BattleActorsClearHiddenFlagEntry* battle_character_find_by_id(u8 index);
extern s32 battle_object_is_ma_model(BattleActorsClearHiddenFlagEntry *entry);

void battle_actors_clear_hidden_flag(u32 encoded_list, s8 mode, s32 override_count) {
    s8 i;
    BattleActorsClearHiddenFlagEntry* entry;
    u8* list;

    list = (u8*)encoded_list;
    if ((s8)override_count >= 0) {
        encoded_list = override_count;
    }

    for (i = 0; i < (s8)encoded_list; i++) {
        entry = battle_character_find_by_id(list[i]);
        if (mode == 1 && battle_object_is_ma_model(entry) != 0) {
            entry = 0;
        }
        if (entry != 0) {
            BattleActorsClearHiddenFlagObject* object;

            object = (BattleActorsClearHiddenFlagObject*)((BattleActorsClearHiddenFlagLink*)entry->field_24)->field_4C;
            object->flags_F0 &= ~0x80000000U;
        }
    }
}
