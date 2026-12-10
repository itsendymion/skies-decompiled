typedef signed int s32;

typedef struct Packet802650A0 {
    s32 state;
    char pad_04[0x1C];
} Packet802650A0;

extern Packet802650A0 Packet_8031D708[];
extern s32 Si_802FC734[];

s32 fn_802650A0(s32 index) {
    s32 result = 1;

    if (Packet_8031D708[index].state == -1 && Si_802FC734[0] != index) {
        result = 0;
    }

    return result;
}
