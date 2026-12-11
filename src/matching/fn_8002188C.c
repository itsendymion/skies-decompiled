typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleSlotCapabilityCodeObject {
    s8 index_00;
    u8 pad_01[0x23];
    s16 subtype_24;
} BattleSlotCapabilityCodeObject;

extern int battle_slot_status_bits(s8 index, u32 mask);

int battle_slot_capability_code(BattleSlotCapabilityCodeObject *object)
{
    int result;

    if (object->index_00 >= 12) {
        result = 0x23;
    } else if (battle_slot_status_bits(object->index_00, 0x400) != 0) {
        result = 0x23;
    } else if (battle_slot_status_bits(object->index_00, 0x800) != 0) {
        switch (object->subtype_24) {
        default:
            result = 0x24;
            break;
        case 1:
        case 3:
            result = 0x25;
            break;
        }
    } else {
        result = 0x23;
    }

    return result;
}
