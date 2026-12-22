typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ActorNodePoseSampleAtVec3 {
    f32 x;
    f32 y;
    f32 z;
} ActorNodePoseSampleAtVec3;

typedef struct ActorNodePoseSampleAtAngles {
    s32 x;
    s32 y;
    s32 z;
} ActorNodePoseSampleAtAngles;

typedef struct ActorNodePoseSampleAtState {
    ActorNodePoseSampleAtVec3 first_state;
    ActorNodePoseSampleAtAngles second_state;
} ActorNodePoseSampleAtState;

typedef struct ActorNodePoseSampleAtObject {
    unsigned char pad_000[0x104];
    ActorNodePoseSampleAtState state;
    unsigned char pad_11c[0xAC];
    void *resource_1c8;
} ActorNodePoseSampleAtObject;

extern const char actor_pose_constants[];
extern const f32 lbl_80348D70;
__declspec(section ".sdata2") extern const char special_model_name_a[];
__declspec(section ".sdata2") extern const char special_model_name_b[];
__declspec(section ".sdata2") extern const char special_model_name_c[];
extern u32 party_route[];
extern int actor_model_class;

extern s32 fn_8025EF88(const char *name, const char *resource);
extern void *actor_node_pose_sample(ActorNodePoseSampleAtObject *object, u32 mode, f32 *first,
                         int first_mode);

void *actor_node_pose_sample_at(ActorNodePoseSampleAtObject *object, s32 mode, f32 *first,
                  s32 first_mode, f32 *second, s32 *second_mode,
                  u32 final_mode)
{
    const char *table = actor_pose_constants;

    if (fn_8025EF88(table + 0x100,
                    (const char *)object->resource_1c8 + 0x24) == 0) {
        actor_model_class = 3;
    } else if (fn_8025EF88(table + 0x110,
                           (const char *)object->resource_1c8 + 0x24) == 0) {
        actor_model_class = 4;
    } else {
        s32 in_special_range = 0;

        if ((s32)party_route[1] >= 500 &&
            (s32)party_route[1] < 600) {
            in_special_range = 1;
        }

        if ((in_special_range ? 1 : 0) == 0) {
            if (fn_8025EF88(table + 0x120,
                            (const char *)object->resource_1c8 + 0x24) == 0) {
                actor_model_class = 2;
            } else if (fn_8025EF88(special_model_name_a,
                                   (const char *)object->resource_1c8 + 0x24) == 0 ||
                       fn_8025EF88(special_model_name_b,
                                   (const char *)object->resource_1c8 + 0x24) == 0 ||
                       fn_8025EF88(table + 0x130,
                                   (const char *)object->resource_1c8 + 0x24) == 0) {
                actor_model_class = 1;
            } else if (fn_8025EF88(special_model_name_c,
                                   (const char *)object->resource_1c8 + 0x24) == 0) {
                actor_model_class = 5;
            } else {
                actor_model_class = 0;
            }
        } else {
            actor_model_class = 0;
        }
    }

    mode &= 0x3FFFFFFF;
    if (final_mode != 0) {
        mode |= 0x80000000;
    }

    if (second != 0 || second_mode != 0) {
        ActorNodePoseSampleAtVec3 saved_first = object->state.first_state;
        ActorNodePoseSampleAtAngles saved_second = object->state.second_state;
        void *result;

        if (second != 0) {
            object->state.first_state = *(ActorNodePoseSampleAtVec3 *)second;
        } else {
            object->state.first_state.z = lbl_80348D70;
            object->state.first_state.y = lbl_80348D70;
            object->state.first_state.x = lbl_80348D70;
        }

        if (second_mode != 0) {
            object->state.second_state = *(ActorNodePoseSampleAtAngles *)second_mode;
        } else {
            object->state.second_state.z = 0;
            object->state.second_state.y = 0;
            object->state.second_state.x = 0;
        }

        result = actor_node_pose_sample(object, mode | 0x40000000, first, first_mode);

        object->state.first_state = saved_first;
        object->state.second_state = saved_second;
        return result;
    } else {
        return actor_node_pose_sample(object, mode, first, first_mode);
    }
}
