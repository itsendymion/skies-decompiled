typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct CollisionPosition {
    f32 x;
    f32 y;
    f32 z;
} CollisionPosition;

typedef struct CollisionCandidate {
    u8 pad_00[0x24];
    u16 flags_24;
} CollisionCandidate;

typedef struct CollisionEntry {
    f32 value_00;
    u32 flags_04;
    u8 pad_08[0x18];
} CollisionEntry;

extern s8 script_byte_variables[];
extern CollisionEntry bridge_ship_records[];
extern u8 party_route[];
extern const f32 lbl_80349DF0;
extern const f32 lbl_80349DF8;
extern const f32 lbl_80349E00;
extern const f32 lbl_80349E04;

s32 ship_class_barrier_test(s32 active, CollisionPosition *position, f32 y,
                CollisionCandidate *candidate)
{
    CollisionEntry *entry;
    u16 flags;
    u32 type;
    f32 difference;
    s32 result;

    result = 0;
    if (active == 0) {
        flags = candidate->flags_24;
        if ((flags & 0x1800) == 0x1800) {
            return 1;
        }

        difference = position->y - y;
        if (lbl_80349DF8 > difference) {
            difference = -difference;
        }
        if (lbl_80349DF0 <= difference) {
            result = 1;
        }
        return result;
    }

    flags = candidate->flags_24;
    entry = &bridge_ship_records[(s8)script_byte_variables[6]];
    if (flags & 0x8000) {
        type = (flags >> 8) & 0x7F;
        switch (type) {
        case 1:
        case 30:
            if ((entry->flags_04 & 1) == 0) {
                result = 1;
            }
            break;
        case 3:
            if ((entry->flags_04 & 2) == 0) {
                result = 1;
            } else if (lbl_80349E00 >= position->y) {
                result = 1;
            }
            break;
        case 5:
            if ((entry->flags_04 & 4) == 0) {
                result = 1;
            }
            break;
        case 7:
            if ((entry->flags_04 & 8) == 0) {
                result = 1;
            }
            break;
        }
    }

    if (*(s32 *)(party_route + 4) == 0x63) {
        if ((entry->flags_04 & 0x10) == 0 &&
            lbl_80349E00 < position->y) {
            result = 1;
        }
        if ((entry->flags_04 & 0x20) == 0 &&
            lbl_80349E04 > position->y) {
            result = 1;
        }
    }

    return result;
}
