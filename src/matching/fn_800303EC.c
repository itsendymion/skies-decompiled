typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleResourcesCountPendingRecord {
    u8 pad_00[0x04];
    void *owner_04;
    u8 pad_08[0x10];
    s32 key_18;
} BattleResourcesCountPendingRecord;

extern BattleResourcesCountPendingRecord *battle_resource_registry;

extern void battle_character_reload_model(s32 key);

static inline void fn_800303EC_clear(s32 *keys, s32 key, s32 value)
{
    s16 index;
    s32 *cursor;

    cursor = keys;
    for (index = 0; index < 0x80; index++) {
        if (key == *cursor) {
            *cursor = value;
        }
        cursor++;
    }
}

s32 battle_resources_count_pending(s32 *keys, s32 create_missing)
{
    s32 *key_ptr;
    s16 index;
    s32 missing;
    s32 key;
    BattleResourcesCountPendingRecord *candidate;
    s16 slot;

    key_ptr = keys;
    missing = 0;
    for (index = 0; index < 0x80; index++) {
        key = *key_ptr;
        if (key != 0) {
            candidate = battle_resource_registry;
            for (slot = 0; slot < 0x80; slot++) {
                if (key == candidate->key_18 && candidate->owner_04 == 0) {
                    break;
                }
                candidate++;
            }
            if (slot == 0x80) {
                if (create_missing != 0) {
                    battle_character_reload_model(key);
                    fn_800303EC_clear(keys, key, 0);
                }
            } else {
                missing++;
            }
        }
        key_ptr++;
    }
    return missing;
}
