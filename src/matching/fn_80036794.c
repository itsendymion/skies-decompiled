typedef unsigned int u32;
typedef signed short s16;

typedef void (*Fn80036794Callback)(void);

/* 0x2C-byte command entry (effect_commands_group3, effect_commands_group5): index, group,
   32-byte command name at +0x04 and an unread hook at +0x24 (both in pad). */
typedef struct BattleCommandTableFindHandlerEntry {
    s16 field_00; /* command index */
    s16 field_02; /* command group (3 or 5 in the known tables) */
    char pad_04[0x24];
    Fn80036794Callback callback_28;
} BattleCommandTableFindHandlerEntry;

/* Returns the +0x28 handler of the first entry whose packed key
   (field_02 << 16) | field_00 equals key, or 0 once an entry's field_00
   equals terminator. Caller: battle_command_dispatch_group5 (effect_commands_group5, terminator 0x13). */
Fn80036794Callback battle_command_table_find_handler(u32 key, BattleCommandTableFindHandlerEntry* entries, s16 terminator) {
    BattleCommandTableFindHandlerEntry* current;
    s16 first;
    int index;

    current = entries;
    index = 0;

    while (1) {
        first = current->field_00;
        if (terminator == first) {
            break;
        }

        if (key == (u32)((current->field_02 << 16) | first)) {
            return entries[(s16)index].callback_28;
        }

        current++;
        index++;
    }

    return 0;
}
