typedef signed int s32;
typedef unsigned short u16;
typedef float f32;

typedef struct CollisionCandidate {
    unsigned char reserved_00[0x24];
    u16 flags_24;
} CollisionCandidate;

extern const f32 lbl_80349E00;
extern const f32 lbl_80349E04;

s32 collision_push_floor_blocked(s32 active, void *unused, f32 position,
                 CollisionCandidate *candidate)
{
    u16 flags;
    u16 type;
    s32 result;

    result = 0;
    if (active != 0 && lbl_80349E00 >= position) {
        flags = candidate->flags_24;
        if (flags & 0x8000) {
            type = (flags >> 8) & 0x7F;
            switch (type) {
            case 1:
            case 3:
            case 30:
                result = 1;
                break;
            case 5:
            case 7:
                if (lbl_80349E04 <= position) {
                    result = 1;
                }
                break;
            }
        }
    }

    return result;
}
