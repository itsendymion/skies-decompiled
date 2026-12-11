typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct ShipPickSlotFacingFarthestState {
    char pad_000[0x54];
    f32 field_054;
} ShipPickSlotFacingFarthestState;

typedef struct ShipPickSlotFacingFarthestObject {
    char pad_000[0x1c8];
    ShipPickSlotFacingFarthestState *state;
} ShipPickSlotFacingFarthestObject;

typedef struct ShipPickSlotFacingFarthestSlot {
    ShipPickSlotFacingFarthestObject *object;
    char pad_004[0x14];
} ShipPickSlotFacingFarthestSlot;

typedef struct ShipPickSlotFacingFarthestRoot {
    char pad_000[0x184];
    ShipPickSlotFacingFarthestSlot slots[8];
} ShipPickSlotFacingFarthestRoot;

extern ShipPickSlotFacingFarthestRoot *route_owners[2];
extern const f32 lbl_8034A8DC;
extern const f32 lbl_8034A8E0;

s32 ship_pick_slot_facing_farthest(s32 side, s32 target) {
    s32 i;
    s32 result;
    s32 difference;
    s32 angle;
    f32 best;
    ShipPickSlotFacingFarthestObject *object;
    f32 absolute;
    ShipPickSlotFacingFarthestRoot **table;

    result = 0;
    best = lbl_8034A8DC;
    table = route_owners;
    for (i = 0; i < 8; i++) {
        object = table[side]->slots[i].object;
        if (object != 0) {
            angle = (s32)(lbl_8034A8E0 * object->state->field_054);
            angle &= 0xffff;
            if (angle >= 0x8000) {
                angle = -(0x10000 - angle);
            }
            difference = (angle - target) & 0xffff;
            if (difference >= 0x8000) {
                difference = -(0x10000 - difference);
            }
            absolute = __fabs((f32)difference);
            if (absolute > best) {
                best = absolute;
                result = i;
            }
        }
    }
    return result;
}
