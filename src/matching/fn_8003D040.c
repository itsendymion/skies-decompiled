typedef unsigned int u32;
typedef short s16;

typedef struct {
    u32 words[6];
} BattleCommandMotionPauseStartCopy;

typedef struct {
    char pad0[0xC];
    BattleCommandMotionPauseStartCopy *unkC;
} BattleCommandMotionPauseStartArg0;

typedef struct {
    char pad0[0x4C];
    void *unk4C;
} BattleCommandMotionPauseStartInner;

typedef struct {
    char pad0[0x24];
    BattleCommandMotionPauseStartInner *unk24;
} BattleCommandMotionPauseStartArg1;

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} BattleCommandMotionPauseStartGlobals;

typedef struct {
    char pad0[0x4];
    BattleCommandMotionPauseStartArg1 *unk4;
    char pad8[0x4C];
    BattleCommandMotionPauseStartCopy copy;
} BattleCommandMotionPauseStartPayload;

typedef struct {
    char pad0[0x24];
    BattleCommandMotionPauseStartPayload *unk24;
} BattleCommandMotionPauseStartNode;

extern void *task_layer4;
extern BattleCommandMotionPauseStartGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];

extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_motion_pause_task(void);
extern BattleCommandMotionPauseStartNode *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *fmt, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_motion_pause_start(BattleCommandMotionPauseStartArg0 *arg0, BattleCommandMotionPauseStartArg1 *arg1) {
    BattleCommandMotionPauseStartCopy *unkC = arg0->unkC;
    void *unk4C = arg1->unk24->unk4C;

    if (battle_command_params_apply_to_actor(unkC, unk4C) != 0) {
        BattleCommandMotionPauseStartNode *node = task_set_task(task_layer4, battle_command_motion_pause_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }

        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }

        battle_state.unk1C4++;
        arena_allocate_filled(&node->unk24, 0x6C, 0);
        {
            BattleCommandMotionPauseStartPayload *payload = node->unk24;
            payload->copy = *unkC;
            payload->unk4 = arg1;
            ((s16 *)&payload->copy)[3] |= 0x2000;
        }
    } else {
        return 0;
    }

    return 1;
}
