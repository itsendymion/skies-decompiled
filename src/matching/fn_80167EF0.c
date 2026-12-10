#pragma fp_contract on
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct State {
    u8 pad00[0x18];
    u32 packed;
    float x, y, z, radius;
} State;
typedef struct Position {
    u8 pad00[0x38];
    float x, y, z;
} Position;
extern Position *player_actor;
extern const float lbl_8034AB08, lbl_8034AB24, lbl_8034AB40, lbl_8034AB58;
extern const double lbl_8034AB50;
extern void *actor_find_by_id(u32), *actor_script_target(void *);
extern int stage_is_open_sky(void);
extern void actor_node_pose_sample_at(void *, int, float *, int, float *, int, int);
extern double fn_802629F0(double, double);
extern float math_signed_sqrt(double);
s8 positional_sfx_distance_level(State *state) {
    void *object;
    void *view;
    float output[3];
    float input[3];
    float horizontal, vertical, distance, total;
    s8 result;
    if (player_actor != 0) {
        object = actor_find_by_id(state->packed >> 16);
        if (object == 0 && stage_is_open_sky() != 0)
            return -0x7F;
        view = actor_script_target(object);
        input[0] = state->x;
        input[1] = state->y;
        input[2] = state->z;
        actor_node_pose_sample_at(view, 3, output, 0, input, 0, 1);
        horizontal = (float)fn_802629F0(player_actor->y - output[1], lbl_8034AB50);
        vertical = (float)fn_802629F0(player_actor->x - output[0], lbl_8034AB50);
        distance = (float)fn_802629F0(player_actor->z - output[2], lbl_8034AB50);
        total = vertical + horizontal;
        total = distance + total;
    } else {
        total = lbl_8034AB58;
    }
    result = (s8)(state->packed & 0xFF);
    if (total >= lbl_8034AB08 && state->radius >= lbl_8034AB08) {
        if (total > (float)fn_802629F0(state->radius, lbl_8034AB50)) {
            result = -0x7F;
        } else {
            float radius = state->radius;
            result = (s8)(int)(lbl_8034AB24 + (float)(result + 0x7E) *
                ((radius - math_signed_sqrt(total)) / radius) - lbl_8034AB40);
        }
    }
    return result;
}
