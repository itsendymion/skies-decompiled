typedef struct {
    unsigned char pad_0[0xC];
    int field_C;
} TitleEnterState6State;

extern TitleEnterState6State main_mode_states;
extern int lbl_80347820;
extern int lbl_80347824;

void title_enter_state6(void) {
    main_mode_states.field_C = 6;
    lbl_80347820 = 0;
    lbl_80347824 = 0;
}
