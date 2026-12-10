typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

#define F32_AT(object, offset) (*(f32 *)((u8 *)(object) + (offset)))
#define U32_AT(object, offset) (*(u32 *)((u8 *)(object) + (offset)))
#define S16_AT(object, offset) (*(s16 *)((u8 *)(object) + (offset)))

void actor_copy_motion_state(void *destination, const void *source)
{
    F32_AT(destination, 0x38) = F32_AT(source, 0x38);
    F32_AT(destination, 0x3C) = F32_AT(source, 0x3C);
    F32_AT(destination, 0x40) = F32_AT(source, 0x40);
    U32_AT(destination, 0x44) = U32_AT(source, 0x44);
    U32_AT(destination, 0x48) = U32_AT(source, 0x48);
    U32_AT(destination, 0x4C) = U32_AT(source, 0x4C);
    F32_AT(destination, 0x50) = F32_AT(source, 0x50);
    F32_AT(destination, 0x54) = F32_AT(source, 0x54);
    F32_AT(destination, 0x58) = F32_AT(source, 0x58);
    F32_AT(destination, 0x104) = F32_AT(source, 0x104);
    F32_AT(destination, 0x108) = F32_AT(source, 0x108);
    F32_AT(destination, 0x10C) = F32_AT(source, 0x10C);
    U32_AT(destination, 0x110) = U32_AT(source, 0x110);
    U32_AT(destination, 0x114) = U32_AT(source, 0x114);
    U32_AT(destination, 0x118) = U32_AT(source, 0x118);
    F32_AT(destination, 0x11C) = F32_AT(source, 0x11C);
    F32_AT(destination, 0x120) = F32_AT(source, 0x120);
    F32_AT(destination, 0x124) = F32_AT(source, 0x124);
    F32_AT(destination, 0xB4) = F32_AT(source, 0xB4);
    F32_AT(destination, 0xB8) = F32_AT(source, 0xB8);
    F32_AT(destination, 0xBC) = F32_AT(source, 0xBC);
    U32_AT(destination, 0xC0) = U32_AT(source, 0xC0);
    U32_AT(destination, 0xC4) = U32_AT(source, 0xC4);
    U32_AT(destination, 0xC8) = U32_AT(source, 0xC8);
    S16_AT(destination, 0x16C) = S16_AT(source, 0x16C);
}
