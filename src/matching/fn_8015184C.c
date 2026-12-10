/* GC/1.3 mwcceppc, default flags plus -fp_contract on. */
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Rotation3 {
    s32 x;
    s32 y;
    s32 z;
} Rotation3;

typedef struct CameraTrack {
    s32 mode;
    u8 pad_004[0x30];
    f32 offset_z;
    f32 offset_x;
    f32 offset_y;
    f32 target_rate;
    f32 position_rate;
    f32 angle_rate;
    f32 angle_x;
    f32 angle_y;
    f32 distance;
    f32 eye_rate;
    f32 eye_height;
    f32 value_60;
    u8 pad_064[0xF0];
    Rotation3 *rotation;
    Vec3 *position;
    Vec3 *offset_b;
    Vec3 *offset_a;
    Vec3 *target;
    s32 initialized;
    Rotation3 last_rotation;
    Rotation3 last_aim;
    u8 pad_184[0xC];
    Vec3 last_eye;
    Vec3 last_position;
    Vec3 eye;
    Rotation3 eye_rotation;
    f32 value_1C0;
    Vec3 current_position;
    Vec3 previous_position;
    Vec3 previous_eye;
    Rotation3 previous_eye_rotation;
} CameraTrack;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_pop(void);
extern void render_matrix_set_identity(s32 matrix);
extern void render_matrix_rotate_yxz(s32 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_transform_point(s32 matrix, Vec3 *in, Vec3 *out);
extern void direction_to_masked_rotation(Rotation3 *out, Vec3 *vector);

static inline s32 WrapAngle(s32 angle) {
    angle &= 0xFFFF;
    if (angle >= 0x8000) {
        angle = -(0x10000 - angle);
    }
    return angle;
}

/* Camera tracking update. rotateX/rotateY and aimX/aimY are assigned only
 * when track->initialized is nonzero, but modes 0 and 1 read them without
 * that guard: recovered retail undefined behaviour, kept
 * without a default initialiser. track->target is dereferenced for the aim
 * vector without the null test used for the blend above. */
void ship_camera_track_update(CameraTrack *track) {
    Vec3 transformed;
    Vec3 offset;
    Rotation3 eyeRotation;
    Rotation3 aim;
    Vec3 toTarget;
    f32 x;
    f32 y;
    f32 z;
    f32 rotateX;
    f32 rotateY;
    f32 aimX;
    f32 aimY;
    f32 positionRate;
    f32 angleRate;
    f32 eyeRate;
    f32 targetRate;
    f32 eyeX;
    f32 eyeY;
    f32 eyeZ;
    s32 angleZ;
    s32 angleY;
    s32 angleX;
    s32 aimAngleZ;
    s32 aimAngleY;
    s32 aimAngleX;
    s32 deltaY;
    s32 deltaX;

    positionRate = track->position_rate / 100.0f;
    angleRate = track->angle_rate / 100.0f;
    eyeRate = track->eye_rate / 100.0f;
    targetRate = track->target_rate / 100.0f;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();

    x = track->position->x;
    y = track->position->y;
    z = track->position->z;
    offset.x = track->offset_x;
    offset.y = track->offset_y;
    offset.z = track->offset_z;
    if (track->offset_a != 0) {
        offset.x += track->offset_a->x;
        offset.y += track->offset_a->y;
        offset.z += track->offset_a->z;
    }
    if (track->offset_b != 0) {
        offset.x += track->offset_b->x;
        offset.y += track->offset_b->y;
        offset.z += track->offset_b->z;
    }
    render_matrix_set_identity(0);
    render_matrix_rotate_yxz(0, track->rotation->x, track->rotation->y, track->rotation->z);
    render_matrix_transform_point(0, &offset, &transformed);
    x += transformed.x;
    y += transformed.y;
    z += transformed.z;

    if (track->target != 0 && targetRate != 0.0f) {
        x = targetRate * (track->target->x - x) + x;
        y = targetRate * (track->target->y - y) + y;
        z = targetRate * (track->target->z - z) + z;
    }

    if (track->initialized != 0 && positionRate != 0.0) {
        if (positionRate == 1.0) {
            x = track->last_position.x;
            y = track->last_position.y;
            z = track->last_position.z;
        } else {
            x = (1.0 - positionRate) * (x - track->last_position.x) + track->last_position.x;
            y = (1.0 - positionRate) * (y - track->last_position.y) + track->last_position.y;
            z = (1.0 - positionRate) * (z - track->last_position.z) + track->last_position.z;
        }
    }
    track->last_position.x = x;
    track->last_position.y = y;
    track->last_position.z = z;

    angleX = track->rotation->x & 0xFFFF;
    if (angleX >= 0x8000) {
        angleX = -(0x10000 - angleX);
    }
    angleY = track->rotation->y & 0xFFFF;
    if (angleY >= 0x8000) {
        angleY = -(0x10000 - angleY);
    }
    angleZ = track->rotation->z & 0xFFFF;
    if (angleZ >= 0x8000) {
        angleZ = -(0x10000 - angleZ);
    }
    if (track->initialized != 0) {
        deltaX = angleX - track->last_rotation.x;
        deltaY = angleY - track->last_rotation.y;
        deltaX = WrapAngle(deltaX);
        deltaY = WrapAngle(deltaY);
        rotateX = deltaX;
        rotateY = deltaY;
    }
    track->last_rotation.x = angleX;
    track->last_rotation.y = angleY;
    track->last_rotation.z = angleZ;

    toTarget.x = track->target->x;
    toTarget.y = track->target->y;
    toTarget.z = track->target->z;
    toTarget.x -= track->position->x;
    toTarget.y -= track->position->y;
    toTarget.z -= track->position->z;
    direction_to_masked_rotation(&aim, &toTarget);
    aimAngleX = aim.x & 0xFFFF;
    if (aimAngleX >= 0x8000) {
        aimAngleX = -(0x10000 - aimAngleX);
    }
    aimAngleY = aim.y & 0xFFFF;
    if (aimAngleY >= 0x8000) {
        aimAngleY = -(0x10000 - aimAngleY);
    }
    aimAngleZ = aim.z & 0xFFFF;
    if (aimAngleZ >= 0x8000) {
        aimAngleZ = -(0x10000 - aimAngleZ);
    }
    if (track->initialized != 0) {
        deltaX = aimAngleX - track->last_aim.x;
        deltaY = aimAngleY - track->last_aim.y;
        aimX = WrapAngle(deltaX);
        aimY = WrapAngle(deltaY);
    }
    track->last_aim.x = aimAngleX;
    track->last_aim.y = aimAngleY;
    track->last_aim.z = aimAngleZ;

    if (eyeRate) {
        angleRate = angleRate * (1.0 - eyeRate / 100.0f);
    }

    {
        Rotation3 rotation = { 0, 0, 0 };
        Vec3 forward;
        Vec3 eyeOut;
        Vec3 look;

        switch (track->mode) {
        case 0:
            rotation.x = angleX;
            rotation.y = angleY;
            rotation.z = angleZ;
            track->angle_x -= 360.0f * (f32)((1.0 - angleRate) * rotateX) / 65536.0f;
            track->angle_y -= 360.0f * (f32)((1.0 - angleRate) * rotateY) / 65536.0f;
            rotation.x = angleX + (s32)(65536.0f * track->angle_x / 360.0f);
            rotation.y = angleY + (s32)(65536.0f * track->angle_y / 360.0f);
            break;
        case 1:
            rotation.x = aimAngleX;
            rotation.y = aimAngleY;
            rotation.z = aimAngleZ;
            track->angle_x -= 360.0f * (f32)((1.0 - angleRate) * aimX) / 65536.0f;
            track->angle_y -= 360.0f * (f32)((1.0 - angleRate) * aimY) / 65536.0f;
            rotation.x = aimAngleX + (s32)(65536.0f * track->angle_x / 360.0f);
            rotation.y = aimAngleY + (s32)(65536.0f * track->angle_y / 360.0f);
            break;
        }

        render_matrix_set_identity(0);
        render_matrix_translate(0, x, y, z);
        render_matrix_rotate_yxz(0, rotation.x, rotation.y, 0);
        if (eyeRate < 1.0) {
            forward.x = 0.0f;
            forward.y = 0.0f;
            forward.z = track->distance;
            render_matrix_transform_point(0, &forward, &eyeOut);
            if (track->initialized != 0 && eyeRate != 0.0) {
                eyeX = (1.0 - eyeRate) * (eyeOut.x - track->last_eye.x) + track->last_eye.x;
                eyeY = (1.0 - eyeRate) * (eyeOut.y - track->last_eye.y) + track->last_eye.y;
                eyeZ = (1.0 - eyeRate) * (eyeOut.z - track->last_eye.z) + track->last_eye.z;
            } else {
                eyeX = eyeOut.x;
                eyeY = eyeOut.y;
                eyeZ = eyeOut.z;
            }
            track->last_eye.x = eyeX;
            track->last_eye.y = eyeY;
            track->last_eye.z = eyeZ;
        } else {
            eyeX = track->last_eye.x;
            eyeY = track->last_eye.y;
            eyeZ = track->last_eye.z;
        }
        eyeY += track->eye_height;
        look.x = x - eyeX;
        look.y = y - eyeY;
        look.z = z - eyeZ;
        direction_to_masked_rotation(&eyeRotation, &look);

        track->previous_position.x = track->current_position.x;
        track->previous_position.y = track->current_position.y;
        track->previous_position.z = track->current_position.z;
        track->current_position.x = x;
        track->current_position.y = y;
        track->current_position.z = z;
        track->previous_eye.x = track->eye.x;
        track->previous_eye.y = track->eye.y;
        track->previous_eye.z = track->eye.z;
        track->eye.x = eyeX;
        track->eye.y = eyeY;
        track->eye.z = eyeZ;
        track->previous_eye_rotation.x = track->eye_rotation.x;
        track->previous_eye_rotation.y = track->eye_rotation.y;
        track->previous_eye_rotation.z = track->eye_rotation.z;
        track->eye_rotation.x = eyeRotation.x;
        track->eye_rotation.y = eyeRotation.y;
        track->eye_rotation.z = eyeRotation.z;
        track->value_1C0 = track->value_60;
        track->initialized = 1;
        render_matrix_pop();
    }
}
