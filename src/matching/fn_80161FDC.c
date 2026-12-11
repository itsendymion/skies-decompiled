typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdPoseLinkStartOwner {
    u8 pad_00[0x16C];
    u16 flag_16C;
} ScriptCmdPoseLinkStartOwner;

typedef struct ScriptCmdPoseLinkStartChild {
    u8 pad_00[8];
    ScriptCmdPoseLinkStartOwner *owner_08;
    u8 pad_0C[0x16C];
    s32 state_178;
    u32 value_17C;
    s32 value_180;
    f32 scalar_184;
    f32 scalar_188;
    f32 scalar_18C;
    long angle_190;
    long angle_194;
    long angle_198;
} ScriptCmdPoseLinkStartChild;

typedef struct ScriptCmdPoseLinkStartRoot {
    u8 pad_00[0x1D8];
    ScriptCmdPoseLinkStartChild *child_1D8;
} ScriptCmdPoseLinkStartRoot;

typedef struct ScriptCmdPoseLinkStartEvent {
    u8 pad_00[0x18];
    u16 id_18;
    u16 pad_1A;
    u32 value_1C;
    f32 scalar_20;
    f32 scalar_24;
    f32 scalar_28;
    f32 angle_2C;
    f32 angle_30;
    f32 angle_34;
} ScriptCmdPoseLinkStartEvent;

__declspec(section ".sdata2") extern const f32 lbl_8034AA80;
__declspec(section ".sdata2") extern const f32 lbl_8034AA98;
__declspec(section ".sdata2") extern const f32 lbl_8034AAA8;
extern void *field_index_spawned_object(u32 id);
extern void attached_actor_pose(ScriptCmdPoseLinkStartRoot *root);

static inline f32 fn_80161FDCConvert(f32 value) {
    s32 intermediate = (s32)value;
    return (f32)intermediate;
}

s32 script_cmd_pose_link_start(ScriptCmdPoseLinkStartRoot *root, ScriptCmdPoseLinkStartEvent *event) {
    ScriptCmdPoseLinkStartRoot *root_reg = root;
    ScriptCmdPoseLinkStartEvent *event_reg = event;
    ScriptCmdPoseLinkStartChild *child = root_reg->child_1D8;
    ScriptCmdPoseLinkStartOwner *owner = child->owner_08;

    if (event_reg->id_18 != 0xFFFF && field_index_spawned_object(event_reg->id_18) == 0) {
        return 0;
    }

    child->state_178 = 1;
    child->value_17C = 0;
    child->value_17C |= event_reg->id_18;
    child->value_180 = event_reg->value_1C;

    child->scalar_184 = lbl_8034AA98 == event_reg->scalar_20
                            ? lbl_8034AA80
                            : event_reg->scalar_20;
    child->scalar_188 = lbl_8034AA98 == event_reg->scalar_24
                            ? lbl_8034AA80
                            : event_reg->scalar_24;
    child->scalar_18C = lbl_8034AA98 == event_reg->scalar_28
                            ? lbl_8034AA80
                            : event_reg->scalar_28;

    {
        f32 angle;
        if (lbl_8034AA98 == event_reg->angle_2C) {
            angle = lbl_8034AA80;
        } else {
            angle = fn_80161FDCConvert(lbl_8034AAA8 * event_reg->angle_2C);
        }
        child->angle_190 = (s32)angle;
    }
    {
        f32 angle;
        if (lbl_8034AA98 == event_reg->angle_30) {
            angle = lbl_8034AA80;
        } else {
            angle = fn_80161FDCConvert(lbl_8034AAA8 * event_reg->angle_30);
        }
        child->angle_194 = (s32)angle;
    }
    {
        f32 angle;
        if (lbl_8034AA98 == event_reg->angle_34) {
            angle = lbl_8034AA80;
        } else {
            angle = fn_80161FDCConvert(lbl_8034AAA8 * event_reg->angle_34);
        }
        child->angle_198 = (s32)angle;
    }

    owner->flag_16C = 1;
    attached_actor_pose(root_reg);
    return 0;
}
