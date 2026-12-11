typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct ScriptCmdAnimateEasedRoute {
    u32 pad_00;
    u32 value_04;
} ScriptCmdAnimateEasedRoute;

typedef struct ScriptCmdAnimateEasedOwner {
    u8 pad_000[0xE8];
    ScriptCmdAnimateEasedRoute *transition_current_E8;
    ScriptCmdAnimateEasedRoute *resource_current_EC;
    ScriptCmdAnimateEasedRoute *transition_previous_F0;
    ScriptCmdAnimateEasedRoute *resource_previous_F4;
    u8 pad_0F8[0x168 - 0xF8];
    s16 state_168;
    u8 pad_16A[6];
    u16 current_id_170;
    u16 previous_id_172;
    u8 pad_174[0x18C - 0x174];
    f32 value_18C;
    f32 value_190;
    u8 pad_194[4];
    u32 changed_198;
    u32 flag_19C;
    f32 value_1A0;
    f32 value_1A4;
    f32 value_1A8;
    u8 pad_1AC[0x258 - 0x1AC];
    f32 value_258;
} ScriptCmdAnimateEasedOwner;

typedef struct ScriptCmdAnimateEasedChild {
    u8 pad_00[8];
    ScriptCmdAnimateEasedOwner *owner_08;
    u8 pad_0C[0x84];
    ScriptCmdAnimateEasedRoute *route_90;
} ScriptCmdAnimateEasedChild;

typedef struct ScriptCmdAnimateEasedRoot {
    u8 pad_000[0x1D8];
    ScriptCmdAnimateEasedChild *child_1D8;
} ScriptCmdAnimateEasedRoot;

typedef struct ScriptCmdAnimateEasedEvent {
    u8 pad_00[0x1C];
    u32 id_1C;
    u32 resource_20;
    f32 value_24;
    f32 duration_28;
    u32 flags_2C;
} ScriptCmdAnimateEasedEvent;

__declspec(section ".sdata2") extern const f32 lbl_8034AA80;
__declspec(section ".sdata2") extern const f32 lbl_8034AA88;
__declspec(section ".sdata2") extern const f32 lbl_8034AA98;
__declspec(section ".sdata2") extern const f32 lbl_8034AAAC;
extern double __fabs(double value);

extern ScriptCmdAnimateEasedRoute *route_chain_list_word(ScriptCmdAnimateEasedOwner *owner, s32 id);
extern s32 actor_route_animation_rate(s32 id, ScriptCmdAnimateEasedOwner *owner,
                       f32 value, f32 divisor);
extern f32 easing_ratio(f32 value, f32 duration, s32 mode);

s32 script_cmd_animate_eased(ScriptCmdAnimateEasedRoot *root, ScriptCmdAnimateEasedEvent *event) {
    ScriptCmdAnimateEasedChild *child = root->child_1D8;
    ScriptCmdAnimateEasedOwner *owner = child->owner_08;

    switch (owner->state_168) {
    case 0: {
        f32 value;
        u32 id;

        id = event->id_1C;
        owner->current_id_170 = id;
        value = event->value_24;
        if (lbl_8034AA98 == value) {
            value = lbl_8034AA88;
        }
        if (lbl_8034AA80 == value) {
            return 0;
        }
        value = lbl_8034AA88 / value;
        if (id == 0xFFFFFFFF) {
            owner->transition_previous_F0 = owner->transition_current_E8;
            owner->value_1A0 = owner->value_18C;
            owner->transition_current_E8 = 0;
            owner->value_18C = lbl_8034AA80;
            owner->value_190 = lbl_8034AA80;
            owner->flag_19C = 1;
            owner->changed_198 = 1;
            return 0;
        }
        if (actor_route_animation_rate(owner->current_id_170, owner,
                        value, event->duration_28) == 0) {
            return 0;
        }
        owner->value_1A8 = lbl_8034AA80;
        if (event->resource_20 == 0x7FFFFFFF) {
            owner->resource_previous_F4 = owner->resource_current_EC;
            owner->resource_current_EC = 0;
        } else {
            ScriptCmdAnimateEasedRoute *route = route_chain_list_word(owner, event->resource_20);
            if (route != owner->resource_current_EC) {
                owner->resource_previous_F4 = owner->resource_current_EC;
                owner->resource_current_EC = route;
            }
        }
        if ((event->flags_2C & 0xFFFF) == 1) {
            child->route_90 = owner->transition_current_E8;
            owner->previous_id_172 = owner->current_id_170;
            return 0;
        }
        owner->value_258 = lbl_8034AA80;
        owner->state_168 = 1;
        /* fall through */
    }
    case 1:
        owner->value_1A4 = easing_ratio(owner->value_258,
                                       event->duration_28,
                                       event->flags_2C >> 16);
        owner->value_258 += lbl_8034AA88;
        if (owner->value_1A4 >= lbl_8034AA88) {
            owner->flag_19C = 1;
            owner->value_1A4 = lbl_8034AA80;
            owner->state_168 = 2;
        } else {
            break;
        }
        /* fall through */
    case 2: {
        if (event->id_1C == 0x7FFFFFFF) {
            owner->value_18C = lbl_8034AA80;
        } else if (event->id_1C == 0x7FFFFFFE) {
            owner->value_18C = (f32)owner->transition_current_E8->value_04 - lbl_8034AA88;
        }
        if (lbl_8034AA80 < owner->value_190) {
            {
                f32 limit = (f32)owner->transition_current_E8->value_04 -
                            lbl_8034AAAC;
                if (owner->value_18C >= limit) {
                    owner->value_190 = lbl_8034AA80;
                    owner->value_18C =
                        (f32)owner->transition_current_E8->value_04 -
                        lbl_8034AA88;
                    return 0;
                }
            }
            {
                f32 limit = (f32)owner->transition_current_E8->value_04 -
                            lbl_8034AA88;
                if (owner->value_18C + owner->value_190 > limit) {
                    event->id_1C = 0x7FFFFFFE;
                }
            }
        } else {
            if (owner->value_18C < (f32)__fabs((f64)owner->value_190)) {
                if (lbl_8034AA80 != owner->value_18C) {
                    event->id_1C = 0x7FFFFFFF;
                } else {
                    owner->value_190 = lbl_8034AA80;
                    owner->value_18C = lbl_8034AA80;
                    return 0;
                }
            } else if (owner->value_18C + owner->value_190 <
                       lbl_8034AA80) {
                event->id_1C = 0x7FFFFFFF;
            }
        }
        break;
    }
    default:
        break;
    }
    return 1;
}
