typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct BattleCommandAllocatePayloadSecondRecord {
    s16 field_00;
    s16 field_02;
    char pad_04[4];
    s32 size_08;
    void* payload_0C;
} BattleCommandAllocatePayloadSecondRecord;

extern int arena_allocate_filled(void**, int, u8);

s32 battle_command_allocate_payload_second(BattleCommandAllocatePayloadSecondRecord* self) {
    u32 key = ((u32)self->field_02 << 16) | (u32)self->field_00;
    s32 size;

    switch (key) {
    case 0x00050000:
        size = 0x24;
        break;
    case 0x00050001:
        size = 0x3C;
        break;
    case 0x00050002:
        size = 0x18;
        break;
    case 0x00050003:
        size = 0x3C;
        break;
    case 0x00050004:
        size = 0x3C;
        break;
    case 0x00050005:
        size = 0x3C;
        break;
    case 0x00050006:
        size = 0x3C;
        break;
    case 0x00050007:
        size = 0x24;
        break;
    case 0x00050008:
        size = 0x18;
        break;
    case 0x00050009:
        size = 0x14;
        break;
    case 0x0005000A:
        size = 0x10;
        break;
    case 0x0005000B:
        size = 0x14;
        break;
    case 0x0005000C:
        size = 0x18;
        break;
    case 0x0005000D:
        size = 0x10;
        break;
    case 0x0005000E:
        size = 0x24;
        break;
    case 0x0005000F:
        size = 0x18;
        break;
    case 0x00050010:
        size = 0x20;
        break;
    case 0x00050011:
        size = 0x20;
        break;
    case 0x00050012:
        size = 0x10;
        break;
    default:
        return 0;
    }

    arena_allocate_filled(&self->payload_0C, size, 0);
    self->size_08 = size;
    return 1;
}
