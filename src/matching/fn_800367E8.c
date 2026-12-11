typedef unsigned int u32;
typedef signed short s16;

typedef int (*Fn800367E8Callback)(int first, int second);

typedef struct BattleMatchDispatchGroup3HandlerEntry {
    s16 field_00;
    s16 field_02;
    char pad_04[0x24];
    Fn800367E8Callback callback_28;
} BattleMatchDispatchGroup3HandlerEntry;

extern BattleMatchDispatchGroup3HandlerEntry effect_commands_group3[];

static inline Fn800367E8Callback find_callback(u32 key, BattleMatchDispatchGroup3HandlerEntry *entries, s16 terminator)
{
    s16 first;
    BattleMatchDispatchGroup3HandlerEntry *current;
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

int battle_match_dispatch_group3_handler(u32 key, int first, int second)
{
    int result = 0;
    Fn800367E8Callback callback;

    callback = find_callback(key, effect_commands_group3, 0x5B);
    if (callback != 0) {
        result = callback(first, second);
    }
    return result;
}
