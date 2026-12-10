typedef unsigned char u8;

extern u8 *lbl_80347D8C;

void fn_80283B10(int index, u8 value) {
    lbl_80347D8C[index * 0xF4 + 0xA0] = value;
}
