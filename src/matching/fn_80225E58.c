typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn80225E58Record {
    void* allocation_00;
    u8 pad_04[4];
    u16 selector_08;
    u8 pad_0A[6];
} Fn80225E58Record;

s16 collision_pool_find(Fn80225E58Record* records, s16 count, u16 selector) {
    int index;

    if (selector != 0xFFFF) {
        for (index = 0; index < count; index++) {
            if (records->allocation_00 != 0 &&
                records->selector_08 == selector) {
                return index;
            }
            records++;
        }
    } else {
        for (index = 0; index < count; index++) {
            if (records->allocation_00 != 0) {
                return index;
            }
            records++;
        }
    }

    return -1;
}
