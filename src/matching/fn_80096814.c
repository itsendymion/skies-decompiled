/* Effective flags: GC/1.3 defaults + -opt nopropagation (required). */
typedef signed short s16;
typedef unsigned short u16;
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Camera {
    char pad_00[4];
    s16 state, next_state;
    char pad_08[0x1C];
    Vec3 target;
    char pad_30[0x10];
    int target_rotation[3];
    Vec3 target_position;
    char pad_58[0x24];
    Vec3 position;
    int rotation[3];
    char pad_94[0xC];
    Vec3 basis;
    char pad_AC[0x30];
    float speed;
    int turn_speed;
    s16 delay;
    char pad_E6[0x46];
    char input[0x28];
    int result;
} Camera;
extern const float lbl_80348B84, lbl_80348BB0, lbl_80348BA4, lbl_80348BAC;
extern int camera_negated_turn_angle(const int *, const Vec3 *);
extern int camera_rotation_from_basis(int *, const Vec3 *, const Vec3 *, const Vec3 *);
extern int camera_submit_request(Vec3 *, void *, const void *);
extern int vector_step_toward(Vec3 *, Vec3 *, float, float);

/* Same algorithm as angle_step_toward_scaled with a fixed 0x1000 range: step a 16-bit angle toward target. */
static inline int approach_angle(int current, int step, int target) {
    int offset = 0x8000 - (u16)current;
    u16 wrapped = target + offset;
    int delta = wrapped - 0x8000;

    if (delta == 0) {
        return target;
    }
    if (delta < 0) {
        delta = -delta;
        step = -step;
    }
    if (delta >= 0x1000) {
        return current + step;
    }
    step = step * delta / 0x1000;
    if (step != 0) {
        return current + step;
    }
    return target;
}
static inline void ramp(Camera *camera) {
    if ((lbl_80348B84 > camera->speed || camera->delay == 0) &&
        lbl_80348BB0 > camera->speed) {
        camera->speed += lbl_80348BA4;
    }
    if (camera->turn_speed < 0x600) camera->turn_speed += 0x100;
    if (camera->delay > 0) camera->delay--;
}
static inline void follow_position(Camera *camera) {
    if (vector_step_toward(&camera->position, &camera->target_position,
                    camera->speed, lbl_80348BAC) != 0) {
        camera->state = camera->next_state;
    }
    camera->result = camera_rotation_from_basis(camera->rotation, &camera->target,
                                &camera->position, &camera->basis);
    camera_submit_request(&camera->position, camera->rotation, camera->input);
    ramp(camera);
}
static inline void follow_rotation(Camera *camera) {
    int rotation[3];
    int reached = vector_step_toward(&camera->position, &camera->target_position, camera->speed, lbl_80348BAC);
    camera->result = camera_rotation_from_basis(rotation, &camera->target, &camera->position, &camera->basis);
    camera->rotation[0] = approach_angle(camera->rotation[0], camera->turn_speed, rotation[0]);
    camera->rotation[1] = approach_angle(camera->rotation[1], camera->turn_speed, rotation[1]);
    if (reached != 0 && rotation[0] == camera->rotation[0] && rotation[1] == camera->rotation[1]) {
        camera->state = camera->next_state;
    }
    camera_submit_request(&camera->position, camera->rotation, camera->input);
    ramp(camera);
}
void camera_state_update(Camera *camera) {
    switch (camera->state) {
    case 1:
        camera->result = camera_negated_turn_angle(camera->target_rotation, &camera->basis);
        camera_submit_request(&camera->target_position, camera->target_rotation, camera->input);
        camera->position.x = camera->target_position.x;
        camera->position.y = camera->target_position.y;
        camera->position.z = camera->target_position.z;
        break;
    case 2:
        camera->rotation[0] = approach_angle(camera->rotation[0], camera->turn_speed, camera->target_rotation[0]);
        camera->rotation[1] = approach_angle(camera->rotation[1], camera->turn_speed, camera->target_rotation[1]);
        if (vector_step_toward(&camera->position, &camera->target_position, camera->speed, lbl_80348BAC) != 0 &&
            camera->rotation[0] == camera->target_rotation[0] && camera->rotation[1] == camera->target_rotation[1]) {
            camera->state = camera->next_state;
        }
        camera->result = camera_negated_turn_angle(camera->rotation, &camera->basis);
        camera_submit_request(&camera->position, camera->rotation, camera->input);
        ramp(camera);
        break;
    case 3:
        follow_position(camera);
        break;
    case 4:
        follow_rotation(camera);
        break;
    case 5:
        camera->result = camera_negated_turn_angle(camera->rotation, &camera->basis);
        camera_submit_request(&camera->position, camera->rotation, camera->input);
        break;
    case 6:
        camera->position.x = camera->target_position.x;
        camera->position.y = camera->target_position.y;
        camera->position.z = camera->target_position.z;
        camera->result = camera_rotation_from_basis(camera->rotation, &camera->target, &camera->position, &camera->basis);
        camera_submit_request(&camera->position, camera->rotation, camera->input);
        break;
    case 7:
        follow_position(camera);
        break;
    }
}
