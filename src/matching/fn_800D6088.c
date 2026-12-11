typedef unsigned short u16;
typedef unsigned char u8;

typedef struct OverlayAllocateQuadAllocation {
    void* first_00;
    void* second_04;
    u16* values_08;
    int count_0C;
    float floats_10[8];
    u16 second_30[8];
    u16 values_40[8];
} OverlayAllocateQuadAllocation;

typedef struct OverlayAllocateQuadOwner {
    char pad_00[0x268];
    OverlayAllocateQuadAllocation* allocation_268;
} OverlayAllocateQuadOwner;

extern void* arena_allocate_list0(int size);
extern const float lbl_803494C8;
extern const float lbl_803494E8;
extern const float lbl_803494EC;

void overlay_allocate_quad(OverlayAllocateQuadOwner* owner) {
    OverlayAllocateQuadAllocation* allocation = arena_allocate_list0(0x50);

    owner->allocation_268 = allocation;
    if (allocation != 0) {
        float* first = (float*)((u8*)allocation + 0x10);
        u16* second = (u16*)((u8*)first + 0x20);
        u16* values = (u16*)((u8*)second + 0x10);

        allocation->first_00 = first;
        allocation->second_04 = second;
        allocation->values_08 = values;
        allocation->count_0C = 4;
        first[1] = lbl_803494C8;
        first[0] = lbl_803494C8;
        values[1] = 0;
        values[0] = 0;
        first[2] = lbl_803494C8;
        first[3] = lbl_803494E8;
        values[2] = 0;
        values[3] = 255;
        first[4] = lbl_803494EC;
        first[5] = lbl_803494E8;
        values[5] = 255;
        values[4] = 255;
        first[6] = lbl_803494EC;
        first[7] = lbl_803494C8;
        values[6] = 255;
        values[7] = 0;
    }
}
