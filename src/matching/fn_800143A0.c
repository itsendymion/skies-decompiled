typedef signed char s8;
typedef signed short s16;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Fn800143A0State {
    char pad_00[0x30];
    s16 state_30;
} Fn800143A0State;

typedef struct Fn800143A0Inner {
    char pad_00[0x20];
    Vec3f current_20;
    Vec3f context_2C;
    Vec3f previous_38;
    char pad_44[0x28];
    Fn800143A0State *state_6C;
} Fn800143A0Inner;

typedef struct Fn800143A0Object {
    char pad_00[0x24];
    Fn800143A0Inner *inner_24;
} Fn800143A0Object;

extern const f32 lbl_803481B8;
extern int battle_selector_next_usable(void);
extern void battle_camera_install_body(int arg0, int arg1);
extern void *battle_character_find_by_id_or_first(s8 index);
extern void battle_status_window_reset_forward(void);
extern int battle_actor_stop(int index, int mode);
extern void battle_camera_capture_current_and_previous(Vec3f *current, Vec3f *previous, void *source, f32 value);
extern void direction_angles_from_a_to_b(void *context, Vec3f *previous, Vec3f *current);
extern void battle_camera_proximity_speed_limit(int arg0, int arg1, int arg2);

void battle_camera_setup_sequence_step(Fn800143A0Object *object) {
    Fn800143A0Inner *inner = object->inner_24;
    Fn800143A0State *state = inner->state_6C;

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
        battle_actor_stop((s16)index, 1);
        battle_camera_capture_current_and_previous(&inner->current_20, &inner->previous_38, source,
                    lbl_803481B8);
        direction_angles_from_a_to_b(&inner->context_2C, &inner->previous_38,
                    &inner->current_20);
        state->state_30 = 1;
    }
    case 1:
        battle_camera_proximity_speed_limit(-1, -1, 0);
        break;
    }
}
