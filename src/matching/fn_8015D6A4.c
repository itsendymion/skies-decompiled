typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn8015D6A4Inner {
    u8 pad0[0x64];
    int counter;
    u8 pad68[0x7C];
    void *unkE4;
    u8 padE8[0x80];
    s16 state;
} Fn8015D6A4Inner;

typedef struct Fn8015D6A4Outer {
    u8 pad0[0x8];
    Fn8015D6A4Inner *inner;
    u8 padC[0x58];
    int counter;
} Fn8015D6A4Outer;

typedef struct Fn8015D6A4Self {
    u8 pad0[0x1D8];
    Fn8015D6A4Outer *outer;
} Fn8015D6A4Self;

typedef struct Fn8015D6A4Arg {
    u8 pad0[0x1C];
    float value;
} Fn8015D6A4Arg;

extern float lbl_8034AA30;

extern int actor_angle_step_to_target(Fn8015D6A4Self *self, int arg);
extern void actor_angle_turn_arm(Fn8015D6A4Self *self, int value, int arg);

/*
 * Script command 8 (actor_message_table): turns the target by `arg` degrees on
 * angle channel 1 and returns 1 until the step completes.
 */
int script_cmd_turn_by_degrees(Fn8015D6A4Self *self, Fn8015D6A4Arg *arg) {
    Fn8015D6A4Outer *outer = self->outer;
    Fn8015D6A4Inner *inner = outer->inner;
    int value;

    switch (inner->state) {
    case 0:
        /* lbl_8034AA30 = 65536/360: degrees to angle units. */
        value = lbl_8034AA30 * arg->value;
        if (inner->unkE4 != 0) {
            actor_angle_turn_arm(self, value, 1);
        }
        outer->counter += value;
        inner->state = 1;
    /* Case 0 falls through: phase 1 steps the angle. */
    case 1:
        return actor_angle_step_to_target(self, 1) == 0;
    default:
        return 0;
    }
}
