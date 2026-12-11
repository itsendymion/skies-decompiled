typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleAiAssignEnemyCommandStep {
    s16 kind_00;
    s16 index_02;
    s16 next_04;
} BattleAiAssignEnemyCommandStep;

typedef struct BattleAiAssignEnemyCommandScript {
    u8 pad_00[0x8A];
    BattleAiAssignEnemyCommandStep steps_8A[];
} BattleAiAssignEnemyCommandScript;

typedef struct BattleAiAssignEnemyCommandActor {
    u8 pad_00[0x1C];
    u32 flags_1C;
    u8 pad_20[0x8E];
    s16 flags_AE;
    u8 pad_B0[0x60];
    BattleAiAssignEnemyCommandScript *script_110;
} BattleAiAssignEnemyCommandActor;

typedef struct BattleAiAssignEnemyCommandAction {
    s32 command_00;
    s8 target_04;
    s8 handler_05;
    s16 value_06;
    u8 pad_08[0x18];
} BattleAiAssignEnemyCommandAction;

extern BattleAiAssignEnemyCommandActor *battle_members[];
extern BattleAiAssignEnemyCommandAction battle_command_records[];
extern s32 (*ai_tests[])(s32 slot, BattleAiAssignEnemyCommandActor *actor);
extern s32 (*ai_target_pickers[])(s32 slot);
extern const char battle_enemy_command_kind_error[];

extern u32 game_rand(void);
extern void debug_print_compiled_out(const char *format, ...);

static inline s16 fn_8008A424_assign(s32 slot, s32 command, u8 handler)
{
    s32 target;
    u8 selected;

    battle_command_records[slot].command_00 = command;
    battle_command_records[slot].handler_05 = handler;
    selected = battle_command_records[slot].handler_05;
    if (selected == 0xFF) {
        target = slot;
    } else {
        target = ai_target_pickers[selected](slot);
        if (target == -1) {
            target = slot;
        }
    }
    battle_command_records[slot].target_04 = target;
    return battle_command_records[slot].command_00;
}

s32 battle_ai_assign_enemy_command(s32 slot)
{
    BattleAiAssignEnemyCommandActor *actor;
    BattleAiAssignEnemyCommandScript *script;
    BattleAiAssignEnemyCommandStep *step;
    s32 position;
    s16 command;
    s16 flags;
    s16 kind;
    s16 index;
    s16 next;

    actor = battle_members[slot];
    if (actor->flags_1C & 0x800) {
        command = fn_8008A424_assign(slot, 0x226, 0x0C);
    } else {
        script = actor->script_110;
        position = 0;
        step = &script->steps_8A[0];
        for (;;) {
            kind = step->kind_00;
            index = step->index_02;
            next = step->next_04;
            switch (kind) {
            case 0:
                if (ai_tests[index](slot, actor) != 0) {
                    position = next - 1;
                } else {
                    position = position + 1;
                }
                step = &script->steps_8A[position];
                continue;
            case 1:
                command = fn_8008A424_assign(slot, index, next);
                break;
            default:
                for (;;) {
                    debug_print_compiled_out(battle_enemy_command_kind_error);
                }
            }
            break;
        }
    }
    switch (command) {
    case 0x226:
        battle_command_records[slot].command_00 = 3;
        flags = actor->flags_AE;
        if (!((flags & 0x20) && (flags & 0x80))) {
            if (flags & 0x80) {
                if ((s32)game_rand() % 10 > 3 && (actor->flags_AE & 0x40)) {
                    battle_command_records[slot].value_06 = 0;
                    break;
                }
            } else {
                battle_command_records[slot].value_06 = 0;
                break;
            }
        }
        battle_command_records[slot].value_06 = 1;
        break;
    case 0x227:
        battle_command_records[slot].command_00 = 4;
        break;
    case 0x228:
        battle_command_records[slot].command_00 = 6;
        break;
    default:
        if (command >= 0x1F4) {
            battle_command_records[slot].command_00 = 1;
            battle_command_records[slot].value_06 = command - 0x1F4;
        } else {
            battle_command_records[slot].command_00 = 0x0C;
            battle_command_records[slot].value_06 = command;
        }
        break;
    }
    return battle_command_records[slot].command_00;
}
