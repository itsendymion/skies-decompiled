typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraActionSwingAroundPointState {
    char pad_00[0x10];
    u32 flags_10;
    f32 value_14;
    s16 start_18;
    s16 end_1C;
} BattleCameraActionSwingAroundPointState;

typedef struct BattleCameraActionSwingAroundPointObject {
    char pad_00[0x20];
    Vec3f field_20;
    Vec3f field_2C;
    Vec3f field_38;
    char pad_44[0x24];
    u32 flags_68;
    u32 field_6C;
    s16 field_70;
    u16 pad_72;
    void *field_74;
    char pad_78[0x10];
    f32 field_88;
    char pad_8C[0x4C];
    f32 field_D8;
    char pad_DC[0x32];
    s16 state_10E;
    char pad_110[0x68];
    BattleCameraActionSwingAroundPointState *state_178;
} BattleCameraActionSwingAroundPointObject;

typedef struct BattleCameraActionSwingAroundPointGlobals {
    char pad_00[0x88];
    BattleCameraActionSwingAroundPointObject data_88;
} BattleCameraActionSwingAroundPointGlobals;

extern BattleCameraActionSwingAroundPointGlobals battle_camera_globals;
extern const f32 lbl_80348748;
extern const f32 lbl_8034875C;
extern void battle_character_resolve_partner(void *object);
extern void battle_camera_install_body(int selector, void *object);
extern f32 battle_camera_extent_selector_1(Vec3f *destination, f32 *magnitude);
extern f32 battle_camera_extent_selector_0(Vec3f *destination, f32 *magnitude);
extern void battle_random_camera_angle(f32 *value);
extern void battle_camera_vector_step_and_forward(Vec3f *current, Vec3f *delta, void *context,
                        f32 y, f32 z);

void battle_camera_action_swing_around_point(BattleCameraActionSwingAroundPointObject *object) {
    battle_character_resolve_partner(object->field_74);

    switch (object->state_10E) {
    case 0:
        object->state_10E = 1;
    case 1:
        if (object->field_70 < object->state_178->start_18) {
            return;
        }

        battle_camera_install_body(1, object);
        if (object->state_178->flags_10 & 0x00000800) {
            battle_camera_extent_selector_1(&object->field_38, &object->field_88);
        } else {
            battle_camera_extent_selector_0(&object->field_38, &object->field_88);
        }
        object->state_10E = 2;

        if (object->state_178->flags_10 & 0x20000000) {
            if (object->state_178->flags_10 & 0x04000000) {
                battle_random_camera_angle(&object->field_D8);
            } else {
                object->field_D8 = lbl_80348748;
            }
        } else if (object->state_178->flags_10 & 0x04000000) {
            battle_random_camera_angle(&object->field_D8);
        } else {
            object->field_D8 = object->state_178->value_14;
        }
    case 2:
        battle_camera_vector_step_and_forward(&object->field_20, &object->field_38, &object->field_2C,
                    object->field_88, object->field_D8);
        if (object->state_178->flags_10 & 0x20000000) {
            object->field_D8 += lbl_8034875C;
        }

        battle_camera_globals.data_88 = *object;
        return;
    default:
        return;
    }
}
