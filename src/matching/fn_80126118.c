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

typedef struct Table {
    s32 count_00;
    u32 entries_04[1];
} Table;

typedef struct Container {
    u8 unknown_00[0x1C];
    Table *table_1C;
} Container;

typedef struct Object {
    u8 unknown_000[0xE8];
    Animation *animation_E8;
    u8 unknown_0EC[4];
    u32 previous_F0;
    u8 unknown_0F4[0x98];
    f32 frame_18C;
    f32 speed_190;
    u8 unknown_194[4];
    s32 field_198;
    s32 field_19C;
    f32 previous_frame_1A0;
    f32 start_frame_1A4;
    u8 unknown_1A8[0x20];
    Container *container_1C8;
} Object;

typedef struct Config {
    u8 base_records[0xAC];
    s8 sequence[0x14];
} Config;

typedef struct Output {
    u8 unknown_00[5];
    s8 current_05;
    s8 previous_06;
    s8 mode_07;
    u8 unknown_08[0xA];
    s8 state_12;
    s8 index_13;
    u8 unknown_14[3];
    s8 base_17;
    u8 unknown_18[2];
    s16 changing_1A;
    u8 unknown_1C[0x50];
    Config config_6C;
    f32 blend_scale_12C;
    f32 margin_130;
} Output;

extern const f32 lbl_8034A19C;

extern void ship_object_copy_transform_state(const void *source, void *destination);
extern u32 route_chain_list_word(Object *object, s32 index);

void ship_selector_step_motion_sequence(Object *object, Output *output) {
    Config *config = &output->config_6C;
    s8 index;
    s8 entry;
    Container *container;
    Table *table;
    u32 result;
    s32 ready;

    if (output->state_12 == 0) {
        return;
    }
    if (output->state_12 == 1) {
        output->state_12 = 2;
        ship_object_copy_transform_state(object, output);
        if (output->current_05 != config->sequence[output->index_13]) {
            output->changing_1A = 0;
            entry = config->sequence[output->index_13];
            if (entry == -1) {
                output->current_05 = config->sequence[0];
            } else {
                output->current_05 = entry;
            }
        } else {
            if (object->frame_18C < (f32)((s16)object->animation_E8->count_04 >> 1)) {
                return;
            }
            output->changing_1A = 1;
            output->previous_06 = output->current_05;
            index = output->current_05;
            container = object->container_1C8;
            if (output->mode_07 != 0) {
                result = route_chain_list_word(object, index);
                object->field_198 = 0;
                object->previous_F0 = (u32)object->animation_E8;
                object->animation_E8 = (Animation *)result;
                object->field_19C = 0;
                object->previous_frame_1A0 = object->frame_18C;
                object->frame_18C = lbl_8034A19C;
                object->start_frame_1A4 = lbl_8034A19C;
            } else {
                object->frame_18C = lbl_8034A19C;
                table = container->table_1C;
                object->animation_E8 = (Animation *)((table->count_00 > index) ? table->entries_04[index] : 0);
            }
        }
    }
    if (object->animation_E8 == 0) {
        ready = 0;
    } else if (object->frame_18C > (f32)object->animation_E8->count_04 - output->blend_scale_12C * object->speed_190 - output->margin_130) {
        ready = 1;
    } else {
        ready = 0;
    }
    if (ready == 1) {
        ship_object_copy_transform_state(object, output);
        output->state_12 = 0;
        output->changing_1A = 0;
        if (output->current_05 == output->previous_06) {
            output->previous_06 = -1;
        }
        output->current_05 = config->base_records[output->base_17 * 0xE];
    }
}
