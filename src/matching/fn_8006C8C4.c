typedef unsigned int u32;
typedef unsigned char u8;

extern u8 battle_state[];

/* Returns 1 when the word at battle_state + 0x68 is zero. */
int battle_state_word_68_is_zero(void) {
    return (int)!*(u32 *)(battle_state + 0x68);
}
