typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ActorScriptResetFinishResource {
    u8 pad_00[0x24];
    void *callback_arg_24;
} ActorScriptResetFinishResource;

typedef struct ActorScriptResetFinishOuter {
    u8 pad_00[0x04];
    ActorScriptResetFinishResource *resource_04;
    u8 pad_08[0x170];
    s32 state_178;
} ActorScriptResetFinishOuter;

typedef struct ActorScriptResetFinishInner {
    u8 pad_00[0xB4];
    f32 value_b4;
    f32 value_b8;
    f32 value_bc;
    void *value_c0;
    void *value_c4;
    void *value_c8;
    u8 pad_cc[0xA0];
    u16 flag_16c;
    u8 pad_16e[0x6A];
    ActorScriptResetFinishOuter *outer_1d8;
} ActorScriptResetFinishInner;

extern const f32 lbl_8034AA80;
extern void attached_actor_pose(void *arg);

void actor_script_reset_finish(ActorScriptResetFinishInner *inner) {
    ActorScriptResetFinishOuter *outer;
    ActorScriptResetFinishResource *resource;
    void *callback_arg;

    if (inner != 0) {
        outer = inner->outer_1d8;
        resource = outer->resource_04;
        callback_arg = resource->callback_arg_24;
        if (outer->state_178 == 3) {
            outer->state_178 = 2;
            attached_actor_pose(callback_arg);
            outer->state_178 = 0;
            inner->flag_16c = 0;
            {
                f32 zero = lbl_8034AA80;
                inner->value_b4 = zero;
                inner->value_b8 = zero;
                inner->value_bc = zero;
            }
            inner->value_c0 = 0;
            inner->value_c4 = 0;
            inner->value_c8 = 0;
        }
    }
}
