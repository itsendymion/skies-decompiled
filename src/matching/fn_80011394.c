typedef signed char s8;
typedef unsigned int u32;

extern void *battle_character_tasks[];
extern float lbl_803481B8;

/* Stops every actor in battle_character_tasks (speed 0, flag 0x20000000 at +0x1EC).
   Actors flagged 0x80000000 at +0xF0 are skipped unless arg0 is set. */
void battle_characters_unfade_all(s8 arg0) {
    float value = lbl_803481B8;
    s8 i;

    for (i = 0; i < 14; i++) {
        unsigned char *entry = battle_character_tasks[i];
        if (entry != 0) {
            unsigned char *obj = *(unsigned char **)(*(unsigned char **)(entry + 0x24) + 0x4C);

            if ((*(u32 *)(obj + 0xF0) & 0x80000000u) || (arg0 != 0)) {
                if (arg0 == 0) {
                    continue;
                }
            }

            *(float *)(obj + 0x164) = value;
            *(u32 *)(obj + 0x1EC) |= 0x20000000;
        }
    }
}
