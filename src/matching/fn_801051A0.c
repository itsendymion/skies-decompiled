typedef signed char s8;
typedef signed short s16;
typedef float f32;

typedef struct GateFadeStateStepObject {
    char pad_00[0x1C];
    f32 value_1C;
    char pad_20[0x148];
    s16 state_168;
    char pad_16A[0x85];
    s8 enabled_1EF;
    s8 value_1F0;
    s8 secondary_1F1;
} GateFadeStateStepObject;

extern void *gate_record_for_object(GateFadeStateStepObject *object);
extern void gate_record_decode(void *record, s8 *enabled, s8 *value, s8 *secondary_value);
extern int route_threshold_compare_own(GateFadeStateStepObject *object, int threshold);
extern int unit_value_step_to_end(f32 *value, f32 delta);
extern const f32 lbl_80349B9C;
extern const f32 lbl_80349BA0;

void gate_fade_state_step(GateFadeStateStepObject *object) {
    void *record;

    if (object == 0) {
        return;
    }

    record = gate_record_for_object(object);
    gate_record_decode(record, &object->enabled_1EF, &object->value_1F0, &object->secondary_1F1);

    switch (object->state_168) {
    case 0:
        if (object->enabled_1EF != 0 && route_threshold_compare_own(object, object->value_1F0) != 0) {
            object->state_168 = 1;
        }
        break;
    case 1:
        if (unit_value_step_to_end(&object->value_1C, lbl_80349B9C) != 0) {
            object->state_168 = 2;
        }
        break;
    case 2:
        if (object->enabled_1EF == 0 || route_threshold_compare_own(object, object->value_1F0) == 0) {
            object->state_168 = 3;
        }
        break;
    case 3:
        if (unit_value_step_to_end(&object->value_1C, lbl_80349BA0) != 0) {
            object->state_168 = 0;
        }
        break;
    }
}
