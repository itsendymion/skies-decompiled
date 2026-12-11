typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef struct ScriptCmdAnimateToEndResource {
    u32 unknown_00;
    u32 value_04;
} ScriptCmdAnimateToEndResource;

typedef struct ScriptCmdAnimateToEndOwner {
    unsigned char pad_00[0xE8];
    ScriptCmdAnimateToEndResource *resource_e8;
    void *value_ec;
    void *value_f0;
    void *value_f4;
    unsigned char pad_f8[0x70];
    s16 state_168;
    s16 pad_16a;
    u16 value_16c;
    u16 value_16e;
    u16 value_170;
    u16 pad_172;
    unsigned char pad_174[0x18];
    f32 value_18c;
    f32 value_190;
    u32 value_194;
    u32 value_198;
    u32 value_19c;
    f32 value_1a0;
} ScriptCmdAnimateToEndOwner;

typedef struct ScriptCmdAnimateToEndRoot {
    unsigned char pad_00[0x1D8];
    struct {
        unsigned char pad_00[8];
        ScriptCmdAnimateToEndOwner *owner_08;
    } *child_1D8;
} ScriptCmdAnimateToEndRoot;

typedef struct ScriptCmdAnimateToEndEvent {
    unsigned char pad_00[0x1C];
    u32 value_1C;
    u32 value_20;
    f32 value_24;
} ScriptCmdAnimateToEndEvent;
__declspec(section ".sdata2") extern const f32 lbl_8034AA80;
__declspec(section ".sdata2") extern const f32 lbl_8034AA88;
__declspec(section ".sdata2") extern const f32 lbl_8034AA98;
__declspec(section ".sdata2") extern const f32 lbl_8034AAAC;
extern double __fabs(double value);
extern s32 actor_route_animation(u16, ScriptCmdAnimateToEndOwner *, f32);
extern void *route_chain_list_word(ScriptCmdAnimateToEndOwner *, s32);
s32 script_cmd_animate_to_end(ScriptCmdAnimateToEndRoot *root, ScriptCmdAnimateToEndEvent *event) {
    ScriptCmdAnimateToEndOwner *owner = root->child_1D8->owner_08;

    switch (owner->state_168) {
    case 0: {
        u32 id = event->value_1C;
        f32 scale;

        owner->value_170 = id;
        scale = event->value_24;
        if (lbl_8034AA98 == scale) {
            scale = lbl_8034AA88;
        }
        if (lbl_8034AA80 == scale) {
            return 0;
        }
        scale = lbl_8034AA88 / scale;

        if (id == 0xFFFFFFFF) {
            owner->value_f0 = owner->resource_e8;
            owner->value_1a0 = owner->value_18c;
            owner->resource_e8 = 0;
            owner->value_18c = lbl_8034AA80;
            owner->value_190 = lbl_8034AA80;
            owner->value_19c = 1;
            owner->value_198 = 1;
            return 0;
        }
        if (actor_route_animation(owner->value_170, owner, scale) == 0) {
            return 0;
        }

        if (event->value_20 == 0x7FFFFFFF) {
            owner->value_f4 = owner->value_ec;
            owner->value_ec = 0;
        } else {
            void *value = route_chain_list_word(owner, event->value_20);
            if (value != owner->value_ec) {
                owner->value_f4 = owner->value_ec;
                owner->value_ec = value;
            }
        }
        owner->state_168 = 1;
        /* fall through */
    }
    case 1: {
        s32 id = event->value_1C;
        if (id == 0x7FFFFFFF) {
            owner->value_18c = lbl_8034AA80;
        } else if (id == 0x7FFFFFFE) {
            owner->value_18c = (f32)owner->resource_e8->value_04 - lbl_8034AA88;
        }

        if (lbl_8034AA80 < owner->value_190) {
            if (owner->value_18c >=
                (f32)owner->resource_e8->value_04 - lbl_8034AAAC) {
                owner->value_190 = lbl_8034AA80;
                owner->value_18c =
                    (f32)owner->resource_e8->value_04 - lbl_8034AA88;
                return 0;
            }
            if (owner->value_18c + owner->value_190 >
                (f32)owner->resource_e8->value_04 - lbl_8034AA88) {
                event->value_1C = 0x7FFFFFFE;
            }
        } else {
            if (owner->value_18c < (f32)__fabs((double)owner->value_190)) {
                if (lbl_8034AA80 != owner->value_18c) {
                    event->value_1C = 0x7FFFFFFF;
                } else {
                    owner->value_190 = lbl_8034AA80;
                    owner->value_18c = lbl_8034AA80;
                    return 0;
                }
            } else if (owner->value_18c + owner->value_190 < lbl_8034AA80) {
                event->value_1C = 0x7FFFFFFF;
            }
        }
        break;
    }
    default:
        break;
    }

    return 1;
}
