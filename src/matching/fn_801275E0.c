typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct Animation {
    u32 unknown_00;
    u32 count_04;
} Animation;
typedef struct Object {
    u8 unknown_00[0xE8];
    Animation *animation_E8;
    u8 unknown_EC[0xA0];
    f32 frame_18C;
    f32 speed_190;
} Object;
/* Byte regions delimit known record-table offsets, not record counts. */
typedef struct Config {
    u8 base_records[0x58];
    u8 transition_records[0x68];
    f32 blend_scale_C0;
} Config;
typedef struct Output {
    u8 unknown_00[5];
    s8 current_05;
    s8 previous_06;
    u8 unknown_07[0xD];
    s8 state_14;
    s8 transition_15;
    u8 unknown_16;
    s8 base_17;
    u8 unknown_18[2];
    s16 changing_1A;
    u8 unknown_1C[0x50];
    Config config_6C;
} Output;
extern void ship_object_copy_transform_state(const void *source, void *destination);
/* Runs an output record's animation transition: state 1 starts it (copy
   transform, pick the transition record), then once the frame reaches
   length - blend_scale * speed it copies again and selects the base record. */
void ship_animation_transition_handoff(Object *object, Output *output) {
    Config *config = &output->config_6C;
    if (output->state_14 == 0)
        return;
    if (output->state_14 == 1) { /* start; falls through to the frame test */
        output->state_14 = 2;
        output->changing_1A = 1;
        ship_object_copy_transform_state(object, output);
        output->current_05 = config->transition_records[output->transition_15 * 0x14];
    }
    if (object->frame_18C < (f32)object->animation_E8->count_04 -
                                config->blend_scale_C0 * object->speed_190)
        return;
    ship_object_copy_transform_state(object, output);
    output->state_14 = 0;
    output->changing_1A = 0;
    /* A previous selection equal to the finished one is invalidated. */
    if (output->current_05 == output->previous_06)
        output->previous_06 = -1;
    output->current_05 = config->base_records[output->base_17 * 0xE];
}
