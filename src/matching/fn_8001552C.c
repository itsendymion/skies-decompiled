typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleObjectModeFromStatusBitsObject {
    unsigned char pad0[0xEC];
    u32 flags;
} BattleObjectModeFromStatusBitsObject;

s32 battle_object_mode_from_status_bits(BattleObjectModeFromStatusBitsObject *object) {
    u32 flags = object->flags;

    if (flags & 0x20) {
        return 1;
    }

    return (flags & 0x40) ? 2 : 0;
}
