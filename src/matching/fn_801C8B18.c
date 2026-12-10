typedef unsigned int u32;

extern u32 lbl_8030B454[0x20];
extern u32 lbl_803474C8;
extern u32 lbl_803474CC;
extern u32 lbl_803474D4;

void model_chunk_clear_slots(void) {
    u32 i;

    for (i = 0; i < 0x20; i++) {
        lbl_8030B454[i] = 0;
    }

    lbl_803474C8 = 0;
    lbl_803474D4 = 1;
    lbl_803474CC = 0;
    ((u32 *)&lbl_803474CC)[1] = 0;
}
