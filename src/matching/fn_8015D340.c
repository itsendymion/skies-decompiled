typedef unsigned int u32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct ScriptCmdFadeValueUpInner {
    u8 pad_000[0x1C];
    float progress_01C;
    u8 pad_020[0x148];
    s16 state_168;
    u8 pad_16A[0x52];
    void *resource_1BC;
} ScriptCmdFadeValueUpInner;

typedef struct ScriptCmdFadeValueUpOuter {
    u32 flags_000;
    u8 pad_004[4];
    ScriptCmdFadeValueUpInner *inner_008;
} ScriptCmdFadeValueUpOuter;

typedef struct ScriptCmdFadeValueUpSelf {
    u8 pad_000[0x1BC];
    void *resource_1BC;
    u8 pad_1C0[0x18];
    ScriptCmdFadeValueUpOuter *outer_1D8;
} ScriptCmdFadeValueUpSelf;

typedef struct ScriptCmdFadeValueUpArg {
    u8 pad_000[0x1C];
    u32 duration_01C;
} ScriptCmdFadeValueUpArg;

extern float lbl_8034AA40;
extern void actor_angle_deltas_discard(ScriptCmdFadeValueUpSelf *self);
extern void collision_sorted_node_insert(void *resource);

int script_cmd_fade_value_up(ScriptCmdFadeValueUpSelf *self, ScriptCmdFadeValueUpArg *arg) {
    ScriptCmdFadeValueUpOuter *outer = self->outer_1D8;
    ScriptCmdFadeValueUpInner *inner = outer->inner_008;
    float limit;
    float amount;

    if (arg->duration_01C == 0) {
        inner->progress_01C = 1.0f;
        outer->flags_000 = outer->flags_000 & 0xFFFFFFF7;
        outer->flags_000 = outer->flags_000 & 0xFFFFFEFF;
        return 0;
    }

    switch (inner->state_168) {
    case 0:
        actor_angle_deltas_discard(self);
        if (inner->resource_1BC == 0) {
            collision_sorted_node_insert(self->resource_1BC);
            inner->resource_1BC = self->resource_1BC;
        }
        outer->flags_000 = outer->flags_000 & 0xFFFFFFF7;
        inner->state_168 = 1;
    case 1:
        amount = lbl_8034AA40 / arg->duration_01C;
        limit = 1.0f;
        inner->progress_01C += amount;
        if (inner->progress_01C >= limit) {
            inner->progress_01C = limit;
            return 0;
        }
    default:
        return 1;
    }
}
