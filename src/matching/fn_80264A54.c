typedef unsigned int u32;
typedef unsigned char u8;

extern u8 Ecb_8031D648[];

#pragma scheduling off
u32 fn_80264A54(int index) {
    index <<= 6;
    return *(u32 *)(Ecb_8031D648 + index + 0x0c);
}
#pragma scheduling reset
