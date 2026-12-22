typedef struct {
    unsigned char pad_0[0xC];
    int field_C;
} TitleEnterState6State;

extern TitleEnterState6State main_mode_states;
extern int title_fade_mode;
extern int title_fade_tick;

void title_enter_state6(void) {
    main_mode_states.field_C = 6;
    title_fade_mode = 0;
    title_fade_tick = 0;
}
