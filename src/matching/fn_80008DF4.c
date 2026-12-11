typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleMatchDispatchPairEntry {
    s16 first_00;
    s16 second_02;
    u8 pad_04[0x0C];
} BattleMatchDispatchPairEntry;

extern s32 battle_command_is_offered(u32 key, void *context);
extern s32 battle_match_dispatch_group3_handler(u32 key, BattleMatchDispatchPairEntry *entry, void *context);
extern s32 battle_command_dispatch_group5(u32 key, BattleMatchDispatchPairEntry *entry, void *context);

s32 battle_match_dispatch_pair(void *context, BattleMatchDispatchPairEntry *entries, s32 first, s16 second)
{
    s16 target;
    s32 found;
    BattleMatchDispatchPairEntry *entry;
    u32 key;
    s16 id;
    s16 kind;
    s32 count;

    count = 0;
    if (entries != 0) {
        entry = entries;
        target = first;
        for (;;) {
            id = entry->first_00;
            kind = entry->second_02;
            if (id < 0) {
                break;
            }
            if (id == target && kind == second) {
                key = (kind << 16) | id;
                found = 0;
                if (battle_command_is_offered(key, context) == 0) {
                    found = 0;
                } else {
                    switch (key) {
                    case 0x30007:
                    case 0x30032:
                    case 0x30041:
                    case 0x3004E:
                        break;
                    default:
                        found = battle_match_dispatch_group3_handler(key, entry, context);
                        break;
                    }
                }
                if (found == 0) {
                    found = battle_command_dispatch_group5(key, entry, context);
                }
                if (found != 0) {
                    count++;
                }
            }
            entry++;
        }
    }
    return count;
}
