typedef signed short s16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCutAdvanceAnimationFrameEntry {
    char pad_00[8];
    u32 flags;
    char pad_0C[8];
    f32 step;
} BattleCutAdvanceAnimationFrameEntry;

typedef struct BattleCutAdvanceAnimationFrameCount {
    char pad_00[4];
    u32 value;
} BattleCutAdvanceAnimationFrameCount;

typedef struct BattleCutAdvanceAnimationFrameObject {
    char pad_00[0x5c];
    BattleCutAdvanceAnimationFrameCount* count;
    char pad_60[8];
    f32 position;
    char pad_6C[4];
    u32 changed;
    char pad_74[0x68];
    BattleCutAdvanceAnimationFrameEntry* entries;
    char pad_E0[0xc];
    u32 flags;
} BattleCutAdvanceAnimationFrameObject;

typedef struct BattleCutAdvanceAnimationFrameInner {
    char pad_00[0x4c];
    BattleCutAdvanceAnimationFrameObject* object;
} BattleCutAdvanceAnimationFrameInner;

typedef struct BattleCutAdvanceAnimationFrameArg {
    char pad_00[0x24];
    BattleCutAdvanceAnimationFrameInner* inner;
} BattleCutAdvanceAnimationFrameArg;

typedef struct BattleCutAdvanceAnimationFrameState {
    char pad_00[0x7c];
    u32 flags;
    char pad_80[8];
    s16 mode;
    s16 lower;
    s16 upper;
} BattleCutAdvanceAnimationFrameState;

extern BattleCutAdvanceAnimationFrameState* battle_cut_record;
extern f32 lbl_803488E8;
extern f32 lbl_803488F0;
extern f32 lbl_8034892C;

void battle_cut_advance_animation_frame(BattleCutAdvanceAnimationFrameArg* arg0, s16 index) {
    BattleCutAdvanceAnimationFrameObject* object = arg0->inner->object;
    f32 step = object->entries[index].step;

    if (battle_cut_record->flags & 0x08000000) {
        step *= lbl_8034892C;
    }

    switch (battle_cut_record->mode) {
        case 2:
        case 3:
            if (!(object->flags & 0x20000000) || (object->flags & 0x10000000)) {
                object->position -= step;
            }
            if ((object->flags & 0x20000000) && (object->flags & 0x08000000) &&
                object->position <= object->entries[index].step) {
                object->position += object->entries[index].step;
            }
            break;
        case 4:
            break;
        default:
            if (!(object->flags & 0x20000000) || (object->flags & 0x10000000)) {
                object->position += step;
            }
            if ((object->flags & 0x20000000) && (object->flags & 0x08000000) &&
                object->position >= object->entries[index].step) {
                object->position -= object->entries[index].step;
            }
            break;
    }

    switch (battle_cut_record->mode) {
        case 1:
            if (object->position > battle_cut_record->upper - lbl_803488E8) {
                if (object->entries[index].flags & 0x08000000) {
                    object->position = battle_cut_record->upper - lbl_803488E8;
                } else {
                    object->position = battle_cut_record->lower;
                }
                object->changed = 1;
            }
            break;
        case 3:
            if (object->position < lbl_803488E8 + battle_cut_record->upper) {
                if (object->entries[index].flags & 0x08000000) {
                    object->position = lbl_803488E8 + battle_cut_record->upper;
                } else {
                    object->position = battle_cut_record->lower;
                }
                object->changed = 1;
            }
            break;
        case 2: {
            f32 position = object->position;
            if (position < 0.0f) {
                if (object->entries[index].flags & 0x08000000) {
                    object->position = 0.0f;
                } else {
                    object->position = object->count->value - lbl_803488E8;
                }
                object->changed = 1;
            }
            break;
        }
        case 0:
        default:
            if (object->position > object->count->value - lbl_803488E8) {
                if (object->entries[index].flags & 0x08000000) {
                    object->position = object->count->value - lbl_803488E8;
                } else {
                    object->position = lbl_803488F0;
                }
                object->changed = 1;
            }
            break;
    }

    if (object->entries[index].flags & 0x00800000) {
        object->changed = 1;
    }
}
