typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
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

typedef struct Record {
    u8 unknown_00;
    s8 next_01;
    s8 target_02;
    u8 unknown_03;
    s8 value_04;
    s8 alternate_05;
    s16 delay_06;
    s16 hold_08;
    u8 unknown_0A[2];
    u32 sound_0C;
    u8 unknown_10[4];
} Record;

typedef struct Config {
    u8 base_records[0x48];
    Record records[6];
    f32 blend_scale_C0;
} Config;

typedef struct Output {
    u8 unknown_00[5];
    s8 current_05;
    s8 previous_06;
    u8 unknown_07;
    s16 field_08;
    u8 unknown_0A[2];
    u16 field_0C;
    s16 field_0E;
    s8 state_10;
    s8 index_11;
    u8 unknown_12[5];
    s8 base_17;
    u8 unknown_18[2];
    s16 changing_1A;
    s16 timer_1C;
    s16 timer_1E;
    u8 unknown_20[0xC];
    s32 sound_2C;
    u8 unknown_30[0x3C];
    Config config_6C;
} Output;

extern void script_request_queue(s32 identifier);
extern void script_request_queue_tag1(s32 identifier);
extern void ship_object_copy_transform_state(const void *source, void *destination);

void ship_animation_transition_step(Object *object, Output *output) {
    s8 next;
    s8 target;
    Record *record;
    s16 delay;
    s32 value;
    s32 alternate;
    Config *config;
    s16 hold;

    config = &output->config_6C;
    record = &config->records[output->index_11];

    if (output->timer_1C != 0) {
        output->timer_1C--;
        if (output->timer_1C == 0 && output->sound_2C != 0) {
            script_request_queue(output->sound_2C);
            output->sound_2C = 0;
        }
    }
    if (output->timer_1E != 0) {
        output->timer_1E--;
        if (output->timer_1E <= 0) {
            output->timer_1E = 0;
            output->sound_2C = record->sound_0C;
            script_request_queue_tag1(output->sound_2C);
        }
    }
    if ((output->state_10 & 0x7F) != 0) {
        value = record->value_04;
        alternate = record->alternate_05;
        next = record->next_01;
        target = record->target_02;
        delay = record->delay_06;
        hold = record->hold_08;
        if ((output->state_10 & 0x80) != 0) {
            output->state_10 &= 0x7F;
            output->changing_1A = 0;
            if (output->current_05 == output->previous_06) {
                output->previous_06 = -1;
            }
            ship_object_copy_transform_state(object, output);
            if ((output->state_10 & 0x7F) == 1) {
                output->field_0E = 0;
                output->field_0C = 0;
                output->current_05 = next;
                output->timer_1E = hold;
                output->timer_1C = delay;
            } else {
                output->field_0E = 2;
                output->field_0C = (u8)alternate;
                output->current_05 = target;
            }
        } else if (!(object->frame_18C < (f32)object->animation_E8->count_04 - config->blend_scale_C0 * object->speed_190)) {
            ship_object_copy_transform_state(object, output);
            output->state_10 = 0;
            output->field_08 = 0;
            output->changing_1A = 0;
            if (output->current_05 == target) {
                output->field_0C = (u8)value;
                output->field_0E = 4;
            } else {
                output->field_0E = 1;
            }
            output->current_05 = config->base_records[output->base_17 * 0xE];
        }
    }
}
