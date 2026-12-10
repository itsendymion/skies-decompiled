typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x6];
    s16 flags;
} fn_80037FD8_obj;

typedef struct {
    u8 pad0[0x1CC];
    u32 flags;
} fn_80037FD8_globals;

extern fn_80037FD8_globals battle_state;

/*
 * Per-frame abort check for command tasks: a config flagged 0x2000 while
 * global flag 0x40 (+0x1CC) is set moves the task to exit phase 0xF9.
 */
int battle_command_task_abort_check(fn_80037FD8_obj *obj, u8 *state) {
    if (obj->flags & 0x2000) {
        if (battle_state.flags & 0x40) {
            int current = *state;
            /* 0xFA: already in the final removal phase. */
            if (current != 0xFA) {
                int ret = 1;
                *state = 0xF9;
                return ret;
            }
        }
    }

    return 0;
}
