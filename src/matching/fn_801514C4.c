typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct ShipCameraTrackStepObject {
    char pad_00[0x34];
    f32 values_34[12];
    f32 steps_64[12];
} ShipCameraTrackStepObject;


extern void ship_camera_track_update(ShipCameraTrackStepObject *object);
extern void ship_camera_clamp_parameter_banks(ShipCameraTrackStepObject *object, s32 mode);

void ship_camera_track_step(ShipCameraTrackStepObject *object, s32 apply)
{
    ship_camera_track_update(object);
    if (apply != 0) {
        object->values_34[0] += object->steps_64[0];
        object->values_34[1] += object->steps_64[1];
        object->values_34[2] += object->steps_64[2];
        object->values_34[3] += object->steps_64[3];
        object->values_34[4] += object->steps_64[4];
        object->values_34[5] += object->steps_64[5];
        object->values_34[6] += object->steps_64[6];
        object->values_34[7] += object->steps_64[7];
        object->values_34[8] = object->values_34[8] * ((1.0 + object->steps_64[8]) - 1.0);
        object->values_34[9] += object->steps_64[9];
        object->values_34[10] += object->steps_64[10];
        object->values_34[11] = object->values_34[11] * ((1.0 + object->steps_64[11]) - 1.0);
        ship_camera_clamp_parameter_banks(object, 0);
    }
}
