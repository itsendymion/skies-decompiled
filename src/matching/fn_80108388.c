typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct OneMotionActorSetupData {
    s32 count_00;
    char pad_04[0x20];
    s32 id_24;
    s32 value_28;
} OneMotionActorSetupData;

typedef struct OneMotionActorSetupChild {
    char pad_00[0x10];
    OneMotionActorSetupData *data_10;
} OneMotionActorSetupChild;

typedef struct OneMotionActorSetupObject {
    char pad_00[0x17A];
    u16 id_17A;
    char pad_17C[0x18C - 0x17C];
    f32 speed_18C;
    f32 turn_190;
    char pad_194[0x1C8 - 0x194];
    OneMotionActorSetupChild *child_1C8;
    char pad_1CC[0x20C - 0x1CC];
    s32 target_20C;
    char pad_210[0x24C - 0x210];
    f32 rate_24C;
} OneMotionActorSetupObject;

extern char one_motion_actor_setup_message1[];
extern char one_motion_actor_setup_message2[];
extern const f32 lbl_80349BB8;
extern const f32 lbl_80349BBC;

struct Fn800C3518Outer;
extern int object_textures_register(struct Fn800C3518Outer *outer);
extern void debug_print_compiled_out(char *format, ...);
extern s32 actor_poll_sync_record(OneMotionActorSetupObject *object);
extern void actor_switch_motion(s32 kind, OneMotionActorSetupObject *object, f32 rate);

s8 one_motion_actor_setup(OneMotionActorSetupObject *object)
{
    OneMotionActorSetupData *data;
    s32 count;
    s8 result = 4;
    OneMotionActorSetupChild *child;
    s32 id;
    s32 value;
    s8 mode;

    object_textures_register((struct Fn800C3518Outer *)object);
    child = object->child_1C8;
    if (child != 0) {
        data = child->data_10;
        if (data != 0) {
            count = data->count_00;
            if (count > 8) {
                id = data->id_24;
                if (id == -1 || (id >= 0x600 && id <= 0x77F)) {
                    object->target_20C = id;
                    result = 1;
                } else {
                    debug_print_compiled_out(one_motion_actor_setup_message1, id);
                }
                value = count > 9 ? data->value_28 : 100;
                object->rate_24C = (f32)value / lbl_80349BBC;
            }
        }
    }
    if (result != 4) {
        switch (actor_poll_sync_record(object)) {
        case 1:
            actor_switch_motion(0, object, object->rate_24C);
            mode = 2;
            break;
        case 2:
            actor_switch_motion(0, object, -object->rate_24C);
            object->turn_190 = lbl_80349BB8;
            mode = 3;
            break;
        default:
            mode = -1;
            break;
        }
        value = mode;
        if (value > 0) {
            result = value;
        } else {
            object->speed_18C = lbl_80349BB8;
            object->turn_190 = lbl_80349BB8;
        }
    } else {
        debug_print_compiled_out(one_motion_actor_setup_message2, object->id_17A);
    }
    return result;
}
