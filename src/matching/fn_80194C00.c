typedef signed char s8;
typedef unsigned char u8;

typedef struct Entry80194C00 {
    u8 bytes[9];
} Entry80194C00;

extern Entry80194C00 lbl_802E98A0[];

Entry80194C00* crew_role_name_record(int index) {
    return &lbl_802E98A0[(s8)index];
}
