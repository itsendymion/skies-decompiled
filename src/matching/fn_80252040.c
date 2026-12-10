typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern u8 *gx;

s32 fn_8025A1A4(f32 value);

void fn_80252040(f32 *matrix) {
    s32 value = fn_8025A1A4(matrix[0]);
    u8 *data = gx;

    *(s32 *)(data + 0x420) = value;
    *(f32 *)(data + 0x424) = matrix[1];
    *(f32 *)(data + 0x428) = matrix[2];
    *(f32 *)(data + 0x42c) = matrix[3];
    *(f32 *)(data + 0x430) = matrix[4];
    *(f32 *)(data + 0x434) = matrix[5];
    *(f32 *)(data + 0x438) = matrix[6];

    *(volatile u8 *)0xCC008000 = 0x10;
    *(volatile u32 *)0xCC008000 = 0x61020;
    *(volatile f32 *)0xCC008000 = *(f32 *)(data + 0x424);
    *(volatile f32 *)0xCC008000 = *(f32 *)(data + 0x428);
    *(volatile f32 *)0xCC008000 = *(f32 *)(data + 0x42c);
    *(volatile f32 *)0xCC008000 = *(f32 *)(data + 0x430);
    *(volatile f32 *)0xCC008000 = *(f32 *)(data + 0x434);
    *(volatile f32 *)0xCC008000 = *(f32 *)(data + 0x438);
    *(volatile u32 *)0xCC008000 = *(u32 *)(data + 0x420);
    *(u16 *)(data + 2) = 1;
}
