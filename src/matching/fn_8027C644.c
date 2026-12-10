typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SlotRecord {
    u8 pad_00[0x50];
    u8 active;
    u8 pad_51[0x6B];
} SlotRecord;

extern SlotRecord lbl_8033A598[];

void fn_8027C644(u32 slot) {
    lbl_8033A598[(u8)slot].active = 0;
}
