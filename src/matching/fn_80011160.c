typedef signed char s8;
typedef unsigned char u8;

extern u8 *battle_character_find_by_id(s8 index);
extern float lbl_803481B8;

/* Zeroes the value at +0x164 (speed) of every indexed actor whose state
   index is not in the 12-byte list `arg0`. */
void battle_characters_unfade_not_listed(u8 *arg0) {
    s8 i;

    for (i = 0; i < 12; i++) {
        u8 *entry = battle_character_find_by_id(i);

        if (entry != 0) {
            s8 j = 0;
            u8 *obj = *(u8 **)(*(u8 **)(entry + 0x24) + 0x4C);

            while (j < 12) {
                if ((s8)obj[0] == (s8)arg0[j]) {
                    break;
                }
                j++;
            }

            if (j == 12) {
                *(float *)(obj + 0x164) = lbl_803481B8;
            }
        }
    }
}
