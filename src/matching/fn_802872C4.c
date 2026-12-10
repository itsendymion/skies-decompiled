typedef signed int s32;

extern s32 light_bank1[];

void light_bank1_set_second_word(s32 arg0) {
    light_bank1[1] = arg0;
}
