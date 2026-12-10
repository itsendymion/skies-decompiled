typedef signed int s32;

extern s32 pad_swap_start_z;

void controller_store_flag_word(s32 value) {
    pad_swap_start_z = value;
}
