typedef signed char s8;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipBarrierHeightOffsetPosition {
    f32 x;
    f32 y;
    f32 z;
} ShipBarrierHeightOffsetPosition;

typedef struct ShipBarrierHeightOffsetCandidate {
    unsigned char pad_00[0x24];
    u16 flags_24;
} ShipBarrierHeightOffsetCandidate;

typedef struct ShipBarrierHeightOffsetEntry {
    f32 value_00;
    u32 flags_04;
    unsigned char pad_08[0x18];
} ShipBarrierHeightOffsetEntry;

extern s8 script_byte_variables[];
extern ShipBarrierHeightOffsetEntry bridge_ship_records[];
__declspec(section ".sdata2") extern const f32 lbl_80349310;
__declspec(section ".sdata2") extern const f32 lbl_80349314;
__declspec(section ".sdata2") extern const f32 lbl_80349318;
__declspec(section ".sdata2") extern const f32 lbl_8034931C;
__declspec(section ".sdata2") extern const f32 lbl_80349320;

f32 ship_barrier_height_offset(ShipBarrierHeightOffsetPosition *position,
                ShipBarrierHeightOffsetCandidate *candidate)
{
    ShipBarrierHeightOffsetEntry *entry;
    u16 flags;
    s32 type;
    f32 result;

    result = lbl_80349310;
    flags = candidate->flags_24;
    entry = &bridge_ship_records[script_byte_variables[6]];
    if ((flags & 0x8000) == 0) {
        return result;
    }

    type = (flags >> 8) & 0x7F;
    switch (type) {
    case 0:
    case 1:
    case 30:
        goto type_01;
    case 2:
    case 3:
        goto type_23;
    case 4:
    case 5:
        goto type_45;
    case 6:
    case 7:
        goto type_67;
    default:
        goto type_zero;
    }

type_01:
    if ((entry->flags_04 & 1) == 0) {
        return lbl_80349314 * entry->value_00;
    }
    if (lbl_80349318 >= position->y) {
        return lbl_8034931C * entry->value_00;
    }
    return result;
type_23:
    if ((entry->flags_04 & 2) == 0) {
        return lbl_80349314 * entry->value_00;
    }
    if (lbl_80349318 >= position->y) {
        return lbl_80349314 * entry->value_00;
    }
    return result;
type_45:
    if ((entry->flags_04 & 4) == 0) {
        return lbl_80349314 * entry->value_00;
    }
    if (!(lbl_80349318 >= position->y)) {
        return result;
    }
    if (!(lbl_80349320 <= position->y)) {
        return result;
    }
    return lbl_8034931C * entry->value_00;
type_67:
    if ((entry->flags_04 & 8) == 0) {
        return lbl_80349314 * entry->value_00;
    }
    if (!(lbl_80349318 >= position->y)) {
        return result;
    }
    if (!(lbl_80349320 <= position->y)) {
        return result;
    }
    return lbl_8034931C * entry->value_00;
type_zero:
    return result;
}
