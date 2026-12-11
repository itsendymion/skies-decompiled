typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn8009D6C0Owner Fn8009D6C0Owner;

typedef struct EffectMotionStartSelection {
    s32 count;
    void *entries[];
} EffectMotionStartSelection;

typedef struct EffectMotionStartEntry {
    u32 kind;
    u32 duration;
} EffectMotionStartEntry;

extern const f32 lbl_80348D70;
extern const f32 lbl_80348D74;

static inline void **selected_entry(Fn8009D6C0Owner *owner) {
    return (void **)((u8 *)owner + 0xE8);
}

static inline f32 *countdown(Fn8009D6C0Owner *owner) {
    return (f32 *)((u8 *)owner + 0x18C);
}

static inline f32 *requested_value(Fn8009D6C0Owner *owner) {
    return (f32 *)((u8 *)owner + 0x190);
}

static inline s32 *update_state(Fn8009D6C0Owner *owner) {
    return (s32 *)((u8 *)owner + 0x198);
}

void effect_motion_start(Fn8009D6C0Owner *owner, s32 index, f32 value) {
    void *context = *(void **)((u8 *)owner + 0x1C8);
    EffectMotionStartSelection *selection =
        *(EffectMotionStartSelection **)((u8 *)context + 0x1C);
    EffectMotionStartEntry *entry;

    if (selection->count > index) {
        entry = selection->entries[index];
    } else {
        entry = 0;
    }

    if (entry != 0) {
        *update_state(owner) = 0;
        *requested_value(owner) = value;
        *selected_entry(owner) = entry;

        if (lbl_80348D70 > value) {
            *countdown(owner) =
                (f32)((EffectMotionStartEntry *)*selected_entry(owner))->duration -
                lbl_80348D74;
        } else {
            *countdown(owner) = lbl_80348D70;
        }
    } else {
        *selected_entry(owner) = 0;
        *requested_value(owner) = lbl_80348D70;
    }
}
