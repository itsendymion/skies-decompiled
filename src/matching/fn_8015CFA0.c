typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct ScriptCmdMovePartTimedInner {
    u8 pad_000[0x168];
    s16 state_168;
} ScriptCmdMovePartTimedInner;

typedef struct ScriptCmdMovePartTimedOuter {
    u8 pad_00[0x08];
    ScriptCmdMovePartTimedInner *inner_08;
} ScriptCmdMovePartTimedOuter;

typedef struct ScriptCmdMovePartTimedSelf {
    u8 pad_000[0x17A];
    u16 id_17A;
    u8 pad_17C[0x5C];
    ScriptCmdMovePartTimedOuter *outer_1D8;
} ScriptCmdMovePartTimedSelf;

typedef struct ScriptCmdMovePartTimedParts {
    u8 pad_00[0x20];
    Vec3 position_20;
} ScriptCmdMovePartTimedParts;

typedef struct ScriptCmdMovePartTimedArg {
    u8 pad_00[0x1A];
    u16 part_1A;
    Vec3 step_1C;
    u32 count_28;
    ScriptCmdMovePartTimedParts *parts_2C;
} ScriptCmdMovePartTimedArg;

extern const f32 lbl_8034AA40;
extern char script_cmd_move_part_timed_message[];

extern ScriptCmdMovePartTimedParts *actor_node_pose_sample_at(ScriptCmdMovePartTimedInner *inner, s32 mode, void *first,
                                    s32 first_mode, void *second, void *second_mode,
                                    u32 final_mode);
extern void debug_print_compiled_out(const char *format, ...);
s32 script_cmd_move_part_timed(ScriptCmdMovePartTimedSelf *self, ScriptCmdMovePartTimedArg *arg) {
    ScriptCmdMovePartTimedInner *inner = self->outer_1D8->inner_08;
    ScriptCmdMovePartTimedParts *parts;
    f32 delta[3];
    s32 i;
    f32 scale;
    f32 x;
    f32 z;
    f32 vz;
    f32 y;
    f32 vx;
    f32 vy;

    switch (inner->state_168) {
    case 0:
        if (arg->count_28 < 1) {
            arg->count_28 = 1;
        }
        parts = actor_node_pose_sample_at(inner, arg->part_1A, 0, 0, 0, 0, 1);
        arg->parts_2C = parts;
        if (parts == 0) {
            debug_print_compiled_out(script_cmd_move_part_timed_message, self->id_17A);
            return 0;
        }
        /* setup reuses the case-1 locals: x/vz hold the target's y/z */
        x = arg->step_1C.y;
        vz = arg->step_1C.z;
        y = parts->position_20.y;
        z = parts->position_20.z;
        delta[0] = arg->step_1C.x - parts->position_20.x;
        delta[1] = x - y;
        delta[2] = vz - z;
        scale = lbl_8034AA40 / (f32)arg->count_28;
        for (i = 0; i < 3; i++) {
            f32 d = delta[i];
            (&arg->step_1C.x)[i] = d * scale;
        }
        inner->state_168 = 1;
    case 1:
        parts = arg->parts_2C;
        x = parts->position_20.x;
        y = parts->position_20.y;
        z = parts->position_20.z;
        vx = arg->step_1C.x;
        vy = arg->step_1C.y;
        vz = arg->step_1C.z;
        parts->position_20.z = z + vz;
        parts->position_20.y = y + vy;
        parts->position_20.x = x + vx;
        if (arg->count_28 <= 1) {
            return 0;
        }
        arg->count_28--;
        break;
    default:
        break;
    }
    return 1;
}
