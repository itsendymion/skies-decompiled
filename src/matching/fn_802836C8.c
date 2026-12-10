typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn802836C8Record {
    u8 pad_0[0xEC];
    u8 flag_ec;
    u8 pad_ed[7];
} Fn802836C8Record;

extern Fn802836C8Record* lbl_80347D8C;

s32 fn_802836C8(s32 index) {
    u32 value = lbl_80347D8C[index].flag_ec;

    return ((u32)(-((s32)value)) | value) >> 31;
}
