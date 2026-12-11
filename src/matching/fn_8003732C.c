typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef s32 (*Fn8003732CCallback)(void*, void*);

/* 0x2C-byte table entry: id, group, char name[0x20] at +0x4, hook at +0x24. */
typedef struct BattleCommandDispatchGroup5Entry {
    s16 field_00;
    s16 field_02;
    char pad_04[0x24];
    Fn8003732CCallback callback_28;
} BattleCommandDispatchGroup5Entry;

extern BattleCommandDispatchGroup5Entry effect_commands_group5[];
extern Fn8003732CCallback battle_command_table_find_handler(u32, BattleCommandDispatchGroup5Entry*, s16);

/* Retail keeps one copy of this body per case. */
#define DISPATCH_CASE(value)                                                   \
    case value: {                                                              \
        Fn8003732CCallback callback = battle_command_table_find_handler(key, effect_commands_group5, 0x13);    \
        s32 callbackResult;                                                    \
        if (callback != 0) {                                                   \
            callbackResult = callback(arg1, arg2);                             \
        } else {                                                               \
            callbackResult = 0;                                                \
        }                                                                      \
        result = callbackResult;                                               \
        break;                                                                 \
    }

/*
 * Fallback dispatcher for group-5 command keys 0x50000..0x50012: looks the key
 * up in effect_commands_group5 (terminator id 0x13) and calls the +0x28 handler with
 * (entry, context). Other keys return 0.
 */
s32 battle_command_dispatch_group5(u32 key, void* arg1, void* arg2) {
    s32 result = 0;

    switch (key) {
    DISPATCH_CASE(0x00050000)
    DISPATCH_CASE(0x00050001)
    DISPATCH_CASE(0x00050002)
    DISPATCH_CASE(0x00050003)
    DISPATCH_CASE(0x00050004)
    DISPATCH_CASE(0x00050005)
    DISPATCH_CASE(0x00050006)
    DISPATCH_CASE(0x00050007)
    DISPATCH_CASE(0x00050008)
    DISPATCH_CASE(0x00050009)
    DISPATCH_CASE(0x0005000A)
    DISPATCH_CASE(0x0005000B)
    DISPATCH_CASE(0x0005000C)
    DISPATCH_CASE(0x0005000D)
    DISPATCH_CASE(0x0005000E)
    DISPATCH_CASE(0x0005000F)
    DISPATCH_CASE(0x00050010)
    DISPATCH_CASE(0x00050011)
    DISPATCH_CASE(0x00050012)
    }

    return result;
}
