typedef signed short s16;
typedef signed int s32;

typedef struct Obj800290E8 {
    s32 flags;
    s32 active;
    char pad8[0x3C];
    s16 value44;
} Obj800290E8;

extern Obj800290E8 *battle_status_windows[];

/*
 * Returns an actor slot's activity mode: -1 if empty or inactive, +0x44 if
 * non-zero, 3 if any of five status flag bits is set, else 0.
 */
s16 battle_slot_activity_mode(s16 index) {
    Obj800290E8 *obj = battle_status_windows[index];
    s16 value;
    s32 flags;

    if (obj == 0) {
        return -1;
    }
    if (obj->active == 0) {
        return -1;
    }

    value = obj->value44;
    if (value != 0) {
        return value;
    }

    flags = obj->flags;
    if ((flags & 0x10000000) || (flags & 0x04000000) || (flags & 0x01000000) ||
        (flags & 0x00400000) || (flags & 0x00200000)) {
        return 3;
    }

    return 0;
}
