typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8015C95CVec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn8015C95CVec3;

typedef struct Fn8015C95CData {
    s32 count_00;
    u8 pad_04[0x20];
    s32 id_24;
} Fn8015C95CData;

typedef struct Fn8015C95CChild {
    u8 pad_00[0x10];
    Fn8015C95CData *data_10;
} Fn8015C95CChild;

typedef struct Fn8015C95CInner {
    u8 pad_000[0x38];
    Fn8015C95CVec3 position_38;
    Fn8015C95CVec3 target_44;
    u8 pad_050[0xC0];
    s32 goal_110;
    s32 goal_114;
    s32 goal_118;
    u8 pad_11C[0x4C];
    s16 state_168;
    u8 pad_16A[8];
    u16 motion_172;
    u8 pad_174[0x1C];
    f32 rate_190;
    u8 pad_194[0x34];
    Fn8015C95CChild *child_1C8;
} Fn8015C95CInner;

typedef struct Fn8015C95COuter {
    u32 flags_00;
    u8 pad_04[4];
    Fn8015C95CInner *inner_08;
    u8 pad_0C[0x10];
    u16 kind_1C;
    u8 pad_1E[2];
    f32 value_20;
} Fn8015C95COuter;

typedef struct Fn8015C95CSelf {
    u8 pad_000[0x17A];
    u16 id_17A;
    u8 pad_17C[0x5C];
    Fn8015C95COuter *outer_1D8;
} Fn8015C95CSelf;

typedef struct Fn8015C95CGlobal {
    u8 pad_00[0x38];
    Fn8015C95CVec3 position_38;
} Fn8015C95CGlobal;

extern Fn8015C95CGlobal *player_actor;
extern char lbl_802B4290[];
extern const f32 lbl_8034AA20;

extern void actor_switch_motion(s32 motion, Fn8015C95CInner *inner, f32 rate);
extern void angle_step_minimum(Fn8015C95CInner *inner, void *target, u32 value, void *owner);
extern void points_to_rotation_checked(Fn8015C95CVec3 *from, Fn8015C95CVec3 *to, s32 *out);
extern u32 rotation_max_difference_steps(Fn8015C95CVec3 *target, s32 *goal);
extern void *actor_node_pose_sample_at(void *object, s32 mode, f32 *first, s32 first_mode, f32 *second, s32 second_mode, s32 flag);
extern void direction_to_rotation(Fn8015C95CVec3 *delta, Fn8015C95CVec3 *out);
extern s32 actor_look_angles_clamp(Fn8015C95CSelf *self, Fn8015C95CVec3 *direction);
extern void debug_print_compiled_out(char *format, ...);
extern s32 script_object_queue_tag22(u32 identifier, s32 field_1C, s32 field_38, s32 field_3C, f32 first, f32 second, f32 third);
extern s32 actor_step_angles_publish(Fn8015C95CInner *inner, f32 value);

s32 script_target_face_player(Fn8015C95CSelf *self)
{
    Fn8015C95COuter *outer;
    Fn8015C95CInner *inner;
    Fn8015C95CData *data;
    u32 value;
    Fn8015C95CVec3 focus;
    Fn8015C95CVec3 delta;
    Fn8015C95CVec3 direction;
    Fn8015C95CVec3 goal;
    Fn8015C95CVec3 mine;

    outer = self->outer_1D8;
    inner = outer->inner_08;
    if (player_actor == (Fn8015C95CGlobal *)self) {
        return 0;
    }
    switch (inner->state_168) {
    case 0:
        data = inner->child_1C8->data_10;
        outer->kind_1C = data->count_00 > 8 ? data->id_24 : 0;
        actor_switch_motion(inner->motion_172, inner, inner->rate_190);
        switch (outer->kind_1C) {
        case 0xA:
            if (player_actor == 0) {
                angle_step_minimum(inner, &inner->target_44, 1, &outer->value_20);
            } else {
                focus.x = player_actor->position_38.x;
                focus.y = inner->position_38.y;
                focus.z = player_actor->position_38.z;
                points_to_rotation_checked(&inner->position_38, &focus, &inner->goal_110);
                value = rotation_max_difference_steps(&inner->target_44, &inner->goal_110);
                angle_step_minimum(inner, &inner->goal_110, value, &outer->value_20);
                outer->flags_00 |= 4;
            }
            break;
        case 0xB:
            actor_node_pose_sample_at(player_actor, 0, &goal.x, 0, 0, 0, 1);
            actor_node_pose_sample_at(inner, 0, &mine.x, 0, 0, 0, 1);
            outer->flags_00 |= 4;
            delta.x = goal.x - mine.x;
            delta.y = goal.y - mine.y;
            delta.z = goal.z - mine.z;
            direction_to_rotation(&delta, &direction);
            if (actor_look_angles_clamp(self, &direction) == 0) {
                debug_print_compiled_out(lbl_802B4290, self->id_17A);
            }
            script_object_queue_tag22(self->id_17A, 0, 3, 0xA, lbl_8034AA20 * (f32)inner->goal_110, lbl_8034AA20 * (f32)inner->goal_114, lbl_8034AA20 * (f32)inner->goal_118);
            return 0;
        case 0xC:
        default:
            return 0;
        }
        inner->state_168 = 1;
    case 1:
        switch (outer->kind_1C) {
        case 0xA:
            return actor_step_angles_publish(inner, outer->value_20) == 0;
        case 0xc:
        case 0xd:
        default:
            return 0;
        }
    default:
        return 1;
    }
}
