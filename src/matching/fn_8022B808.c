typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn8022B808Inner {
    u8 pad_00[0x20];
    void* value_20;
} Fn8022B808Inner;

typedef struct Fn8022B808Resource {
    u8 pad_00[0x04];
    Fn8022B808Inner* inner_04;
} Fn8022B808Resource;

typedef struct Fn8022B808State {
    s32 state_00;
    u8 pad_04[0x04];
    s32 mode_08;
    s32 input_state_0C;
    u8 field_10[0x04];
    s32 flag_14;
    s32 flag_18;
    s32 flag_1C;
} Fn8022B808State;

extern char lbl_802D9F9C[];
extern Fn8022B808Resource* lbl_80347854;

extern void memory_card_reset_poll_state(void);
extern s32 memory_card_poll_both_slots(void* value);
extern Fn8022B808Resource* model_load_with_textures(char* name);
extern void texture_cache_register_list(void* value);
extern void fade_restart_with_idle_dimmer(void);
extern void fade_set_black_now(void);

void storage_screen_setup(Fn8022B808State* state) {
    memory_card_reset_poll_state();
    state->input_state_0C = memory_card_poll_both_slots(state->field_10);

    if (state->input_state_0C == 0) {
        state->mode_08 = 0;
        state->state_00 = 7;
    } else {
        state->mode_08 = 2;
        lbl_80347854 = model_load_with_textures(lbl_802D9F9C);
        texture_cache_register_list(lbl_80347854->inner_04->value_20);
        fade_restart_with_idle_dimmer();
        fade_set_black_now();
        state->flag_18 = 1;
        state->flag_1C = 1;

        if (state->input_state_0C == 2) {
            state->state_00 = 3;
            state->flag_14 = 1;
        } else {
            state->state_00 = 2;
        }
    }
}
