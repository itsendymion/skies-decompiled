typedef unsigned char u8;

extern u8 lbl_803421B8[][0x10];
extern u8 lbl_80342238[];

u8 fn_80282354(u8 index, u8 group) {
    if (group != 0xFF) {
        return lbl_803421B8[group][index];
    }
    return lbl_80342238[index];
}
