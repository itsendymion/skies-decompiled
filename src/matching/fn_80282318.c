typedef unsigned char u8;

extern u8 lbl_803421B8[][0x10];
extern u8 lbl_80342238[];

void fn_80282318(u8 index, u8 group, u8 value) {
    if (group != 0xFF) {
        lbl_803421B8[group][index] = value;
    } else {
        lbl_80342238[index] = value;
    }
}
