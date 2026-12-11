typedef signed char s8;
typedef signed short s16;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCameraSetupSequenceStepState {
    char pad_00[0x30];
    s16 state_30;
} BattleCameraSetupSequenceStepState;

typedef struct BattleCameraSetupSequenceStepInner {
    char pad_00[0x20];
    Vec3f current_20;
    Vec3f context_2C;
    Vec3f previous_38;
    char pad_44[0x28];
    BattleCameraSetupSequenceStepState *state_6C;
} BattleCameraSetupSequenceStepInner;

typedef struct BattleCameraSetupSequenceStepObject {
    char pad_00[0x24];
    BattleCameraSetupSequenceStepInner *inner_24;
} BattleCameraSetupSequenceStepObject;

extern const f32 lbl_803481B8;
extern int battle_selector_next_usable(void);
extern void battle_camera_install_body(int arg0, int arg1);
extern void *battle_character_find_by_id_or_first(s8 index);
extern void battle_status_window_reset_forward(void);
extern int battle_character_unfade(int index, int mode);
extern void battle_camera_capture_current_and_previous(Vec3f *current, Vec3f *previous, void *source, f32 value);
extern void direction_angles_from_a_to_b(void *context, Vec3f *previous, Vec3f *current);
extern void battle_camera_fade_characters_near_eye(int arg0, int arg1, int arg2);

void battle_camera_setup_sequence_step(BattleCameraSetupSequenceStepObject *object) {
    BattleCameraSetupSequenceStepInner *inner = object->inner_24;
    BattleCameraSetupSequenceStepState *state = inner->state_6C;

    switch (state->state_30) {
    case 0: {
        void *source;
        int index = battle_selector_next_usable();

        if (index < 0) {
            index = 0;
        }

        battle_camera_install_body(2, 0);
        source = battle_character_find_by_id_or_first((s8)index);
        battle_status_window_reset_forward();
        battle_character_unfade((s16)index, 1);
        battle_camera_capture_current_and_previous(&inner->current_20, &inner->previous_38, source,
                    lbl_803481B8);
        direction_angles_from_a_to_b(&inner->context_2C, &inner->previous_38,
                    &inner->current_20);
        state->state_30 = 1;
    }
    case 1:
        battle_camera_fade_characters_near_eye(-1, -1, 0);
        break;
    }
}
