typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct BattleCommandAllocatePayloadRecord {
    s16 field_00;
    s16 field_02;
    char pad_04[4];
    s32 size_08;
    void *payload_0C;
} BattleCommandAllocatePayloadRecord;

extern int arena_allocate_filled(void **, int, u8);

s32 battle_command_allocate_payload(BattleCommandAllocatePayloadRecord *self) {
    u32 key = ((u32)self->field_02 << 16) | (u32)self->field_00;
    s32 size;

    switch (key) {
    case 0x00030000:
        size = 0x4C;
        break;
    case 0x00030001:
        size = 0x44;
        break;
    case 0x00030011:
        size = 0x58;
        break;
    case 0x00030002:
    case 0x00030046:
        size = 0x164;
        break;
    case 0x00030003:
    case 0x00030048:
        size = 0x194;
        break;
    case 0x00030004:
        size = 0x1C;
        break;
    case 0x00030005:
        size = 0x1A8;
        break;
    case 0x00030006:
        size = 0x30;
        break;
    case 0x00030007:
        size = 0x14;
        break;
    case 0x00030008:
        size = 0x16C;
        break;
    case 0x00030009:
        size = 0x50;
        break;
    case 0x0003000A:
        size = 0x18;
        break;
    case 0x0003000B:
        size = 0x38;
        break;
    case 0x0003000C:
        size = 0x1A0;
        break;
    case 0x0003000D:
        size = 0x174;
        break;
    case 0x0003000E:
        size = 0x11C;
        break;
    case 0x0003000F:
        size = 0x28;
        break;
    case 0x00030010:
        size = 0x28;
        break;
    case 0x00030012:
        size = 0x90;
        break;
    case 0x00030013:
        size = 0x7C;
        break;
    case 0x00030014:
        size = 0x14C;
        break;
    case 0x00030015:
        size = 0x174;
        break;
    case 0x00030016:
        size = 0x2C;
        break;
    case 0x00030017:
        size = 0x84;
        break;
    case 0x00030018:
        size = 0x2C;
        break;
    case 0x00030019:
        size = 0x58;
        break;
    case 0x0003001A:
        size = 0x15C;
        break;
    case 0x0003001B:
        size = 0x128;
        break;
    case 0x0003001C:
        size = 0x174;
        break;
    case 0x0003001D:
        size = 0x70;
        break;
    case 0x0003001E:
        size = 0x70;
        break;
    case 0x0003001F:
        size = 0x1C;
        break;
    case 0x00030020:
        size = 0x20;
        break;
    case 0x00030021:
        size = 0x34;
        break;
    case 0x00030022:
        size = 0x1C;
        break;
    case 0x00030023:
        size = 0x1C;
        break;
    case 0x00030024:
        size = 0x20;
        break;
    case 0x00030025:
        size = 0x58;
        break;
    case 0x00030026:
        size = 0x34;
        break;
    case 0x00030027:
        size = 0x3C;
        break;
    case 0x00030028:
        size = 0x54;
        break;
    case 0x00030029:
        size = 0x28;
        break;
    case 0x0003002A:
        size = 0x24;
        break;
    case 0x0003002B:
        size = 0x2C;
        break;
    case 0x0003002C:
        size = 0x44;
        break;
    case 0x0003002D:
        size = 0x2C;
        break;
    case 0x0003002E:
        size = 0x20;
        break;
    case 0x0003002F:
        size = 0x178;
        break;
    case 0x00030030:
        size = 0x30;
        break;
    case 0x00030031:
        size = 0x34;
        break;
    case 0x00030032:
        size = 0x14;
        break;
    case 0x00030033:
        size = 0x15C;
        break;
    case 0x00030034:
        size = 0x38;
        break;
    case 0x00030035:
        size = 0x18;
        break;
    case 0x00030036:
        size = 0x2C;
        break;
    case 0x00030037:
        size = 0x28;
        break;
    case 0x00030038:
        size = 0x30;
        break;
    case 0x00030039:
        size = 0x12C;
        break;
    case 0x0003003A:
    case 0x0003004F:
        size = 0x28;
        break;
    case 0x0003003B:
        size = 0x24;
        break;
    case 0x0003003C:
        size = 0x54;
        break;
    case 0x0003003D:
        size = 0x18;
        break;
    case 0x0003003E:
        size = 0x30;
        break;
    case 0x0003003F:
        size = 0x2C;
        break;
    case 0x00030040:
        size = 0x18;
        break;
    case 0x00030041:
        size = 0x18;
        break;
    case 0x00030042:
        size = 0x3C;
        break;
    case 0x00030043:
        size = 0x58;
        break;
    case 0x00030044:
        size = 0x20;
        break;
    case 0x00030045:
        size = 0x3C;
        break;
    case 0x00030047:
        size = 0x20;
        break;
    case 0x00030049:
        size = 0x1C;
        break;
    case 0x0003004A:
        size = 0x188;
        break;
    case 0x0003004B:
        size = 0x68;
        break;
    case 0x0003004C:
        size = 0x1C;
        break;
    case 0x0003004D:
        size = 0x38;
        break;
    case 0x0003004E:
        size = 0x14;
        break;
    case 0x00030050:
        size = 0x50;
        break;
    case 0x00030051:
        size = 0x9C;
        break;
    case 0x00030052:
        size = 0x1C;
        break;
    case 0x00030053:
        size = 0x90;
        break;
    case 0x00030054:
        size = 0xA8;
        break;
    case 0x00030055:
        size = 0x3C;
        break;
    case 0x00030056:
        size = 0x44;
        break;
    case 0x00030057:
        size = 0x2C;
        break;
    case 0x00030058:
        size = 0x7C;
        break;
    case 0x00030059:
    case 0x0003005A:
        size = 0x18;
        break;
    default:
        return 0;
    }

    arena_allocate_filled(&self->payload_0C, size, 0);
    self->size_08 = size;
    return 1;
}
