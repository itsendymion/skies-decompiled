typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Fn80018B80Arg {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    u8 pad_10[8];
    u32 word_18;
    u32 word_1C;
    u8 pad_20[8];
    int flag_28;
    u32 word_2C;
} Fn80018B80Arg;

typedef struct Fn8007E690Work {
    u8 pad_00[0x0C];
    f32 field_0C;
    Fn80018B80Arg motion;
    u32 field_40;
    u32 field_44;
    f32 field_48;
} Fn8007E690Work;

typedef struct Fn8007E690Inner {
    void *object;
    u8 pad_04[4];
    void *resource;
    u8 pad_0C[0x40];
    Fn8007E690Work *work;
} Fn8007E690Inner;

typedef struct Fn8007E690State {
    u8 pad_00[0x19];
    u8 initialized;
    u8 pad_1A[0xA];
    Fn8007E690Inner *inner;
} Fn8007E690State;

typedef struct Fn8007E690Global {
    u8 pad_00[8];
    u32 flags;
    u8 pad_0C[4];
    f32 value_10;
    f32 value_14;
    u32 value_18;
    f32 value_1C;
} Fn8007E690Global;

extern Fn8007E690Global battle_stage_state;
extern const f32 lbl_80348AB0;

typedef struct Fn80074A3CNode {
    void *field_00;
    void *field_04;
    Vec3f position;
} Fn80074A3CNode;

extern int battle_object_operation_return_one(void *object, Fn80074A3CNode **result);
extern int battle_camera_axis_boundary_adjust(Vec3f *value, f32 *result, u8 axis);
extern int battle_character_push_draw_context(Fn80018B80Arg *arg0);
extern void render_texture_select_list(void *resource);
extern void battle_model_reference_draw(Fn8007E690Inner *inner);
extern void battle_character_pop_draw_context(void);

void battle_stage_backdrop_motion(Fn8007E690State *state) {
    Fn8007E690Inner *inner = state->inner;
    Fn8007E690Work *work = inner->work;

    switch (state->initialized) {
    case 0:
        state->initialized = 1;
        work->field_0C = lbl_80348AB0;
        return;
    default:
        break;
    }

    if ((battle_stage_state.flags & 0x80000000u) != 0) {
        work->motion.field_00 += battle_stage_state.value_10;
        if (work->motion.field_00 <= -1.0f) {
            work->motion.field_00 = -1.0f;
        }
    } else if ((battle_stage_state.flags & 0x40000000u) != 0) {
        work->motion.field_00 += battle_stage_state.value_10;
        if (work->motion.field_00 >= lbl_80348AB0) {
            work->motion.field_00 = 0.0001f;
            battle_stage_state.flags &= ~0x40000000u;
        }
    } else {
        work->motion.field_00 = 0.0001f;
    }

    if ((battle_stage_state.flags & 0x08000000u) != 0) {
        work->field_40 = 1;
        work->field_44 = battle_stage_state.value_18;
        work->field_48 = battle_stage_state.value_1C;
    } else {
        work->field_40 = 0;
    }

    if ((battle_stage_state.flags & 0x04000000u) == 0) {
        struct MotionProbe {
            f32 collision;
            Fn80074A3CNode *value;
            Vec3f result;
        } probe;
        u8 axis;
        double magnitude_x;
        double magnitude_z;

        battle_object_operation_return_one(inner->object, &probe.value);
        probe.result.x = probe.value->position.x;
        probe.result.y = probe.value->position.y;
        probe.result.z = probe.value->position.z;
        magnitude_x = __fabs(probe.result.x);
        magnitude_z = __fabs(probe.result.z);
        if ((f32)magnitude_x > (f32)magnitude_z)
            axis = 0;
        else
            axis = 1;

        if (battle_camera_axis_boundary_adjust(&probe.result, &probe.collision, axis) != 0) {
            if ((battle_stage_state.flags & 0x40000000u) != 0) {
                if (probe.collision < work->motion.field_00) {
                    work->motion.field_00 = probe.collision;
                    battle_stage_state.flags &= ~0x40000000u;
                }
            } else {
                work->motion.field_00 = probe.collision;
            }
        }
    }

    if (battle_character_push_draw_context(&work->motion) != 0) {
        render_texture_select_list(inner->resource);
        if (work->motion.field_00 > -1.0f) {
            battle_model_reference_draw(inner);
        }
        battle_character_pop_draw_context();
    }
}
