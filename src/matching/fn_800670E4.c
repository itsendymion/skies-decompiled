typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef void (*ActorCallback)(void *);

typedef struct BattleCharacterInstallActionCallbackEntry {
    s16 type_00;
    s16 kind_02;
    s16 callback_index_04;
    u8 pad_06[0x06];
    s16 alternate_0C;
    u8 pad_0E[0x0A];
} BattleCharacterInstallActionCallbackEntry;

typedef struct BattleCharacterInstallActionCallbackRecord {
    u8 pad_000[0xDC];
    BattleCharacterInstallActionCallbackEntry *entries_0DC;
    ActorCallback callback_0E0;
} BattleCharacterInstallActionCallbackRecord;

typedef struct BattleCharacterInstallActionCallbackOuter {
    u8 pad_00[0x4C];
    BattleCharacterInstallActionCallbackRecord *record_4C;
} BattleCharacterInstallActionCallbackOuter;

extern ActorCallback effect_character_kind_callbacks[];

/* Find the entry for (type, alternate) in the record's kind-3-terminated
 * entry table; unless probe_only, install that entry's callback. */
s32 battle_character_install_action_callback(BattleCharacterInstallActionCallbackOuter *outer, s16 type, s16 alternate, s8 probe_only) {
    BattleCharacterInstallActionCallbackRecord *record = outer->record_4C;
    s32 index;

    for (index = 0; record->entries_0DC[index].kind_02 != 3; index++) {
        if (type == record->entries_0DC[index].type_00) {
            switch (type) {
            case 0x18:
            case 0x19:
            case 0x1D:
            case 0x1E:
                if (alternate == record->entries_0DC[index].alternate_0C) {
                    if (probe_only == 0) {
                        record->callback_0E0 = effect_character_kind_callbacks[record->entries_0DC[(s16)index].callback_index_04];
                    }
                    return index;
                }
                break;
            default:
                if (probe_only == 0) {
                    record->callback_0E0 = effect_character_kind_callbacks[record->entries_0DC[(s16)index].callback_index_04];
                }
                return index;
            }
        }
    }
    if (type == 0xE && probe_only == 0) {
        record->callback_0E0 = effect_character_kind_callbacks[13];
        return 0;
    }
    if (type == 0x25 && probe_only == 0) {
        record->callback_0E0 = effect_character_kind_callbacks[14];
        return 0;
    }
    return -1;
}
