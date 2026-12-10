typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } Fn80038398Source;
typedef struct { char pad0[0x4C]; void *value4C; } Fn80038398TargetInner;
typedef struct { char pad0[0x24]; Fn80038398TargetInner *inner24; } Fn80038398Target;
typedef struct { char pad0[0x1C4]; int count1C4; } Fn80038398Globals;
typedef struct {
    char pad0[0x4];
    Fn80038398Target *target4;
    char pad8[0x34];
    void *source3C;
} Fn80038398Payload;
typedef struct { char pad0[0x24]; Fn80038398Payload *payload24; } Fn80038398Node;

extern void *task_layer4;
extern Fn80038398Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_screen_eff_task(void);
extern Fn80038398Node *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_screen_eff_start(Fn80038398Source *source, Fn80038398Target *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        Fn80038398Node *node = task_set_task(task_layer4, battle_command_screen_eff_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0x40, 0);
        {
            Fn80038398Payload *payload = node->payload24;
            payload->source3C = source_value;
            payload->target4 = target;
        }
    }
    return 1;
}
