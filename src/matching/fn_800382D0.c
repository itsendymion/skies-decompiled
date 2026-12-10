typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } Fn800382D0Source;
typedef struct { char pad0[0x4C]; void *value4C; } Fn800382D0TargetInner;
typedef struct { char pad0[0x24]; Fn800382D0TargetInner *inner24; } Fn800382D0Target;
typedef struct { char pad0[0x1C4]; int count1C4; } Fn800382D0Globals;
typedef struct {
    char pad0[0x4];
    Fn800382D0Target *target4;
    char pad8[0x18];
    void *source20;
} Fn800382D0Payload;
typedef struct { char pad0[0x24]; Fn800382D0Payload *payload24; } Fn800382D0Node;

extern void *task_layer4;
extern Fn800382D0Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_ext_chara_task(void);
extern Fn800382D0Node *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_ext_chara_start(Fn800382D0Source *source, Fn800382D0Target *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        Fn800382D0Node *node = task_set_task(task_layer4, battle_command_ext_chara_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0x24, 0);
        {
            Fn800382D0Payload *payload = node->payload24;
            payload->source20 = source_value;
            payload->target4 = target;
        }
    }
    return 1;
}
