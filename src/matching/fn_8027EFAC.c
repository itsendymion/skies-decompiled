typedef unsigned char u8;
typedef unsigned int u32;

typedef int (*Fn8027EFACCallback)(u32 value, u32 field);

extern Fn8027EFACCallback lbl_80347D90;

int fn_8027EFAC(u8 *object, u32 value) {
    if (lbl_80347D90 == 0) {
        return 0;
    }

    return lbl_80347D90(value, *(u32 *)(object + 0x18));
}
