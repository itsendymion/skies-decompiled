typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;

typedef struct BattleStatusWindowSettersObj {
    s32 flags;
    s32 active;
    char pad8[0xA];
    s16 state;
    char pad14[0xC];
    float value20;
    char pad24[4];
    s32 value28;
    char pad2C[0x10];
    u16 flags3C;
    u16 flags3E;
    char pad40[4];
    s16 mode44;
    s16 value46;
    s16 value48;
    char pad4A[0x24];
    s16 value6E;
    char pad70[0x184];
    void *owner;
} BattleStatusWindowSettersObj;

typedef struct BattleStatusWindowSetActivityOwner {
    char pad0[0x19];
    char active19;
} BattleStatusWindowSetActivityOwner;

typedef struct BattleStatusWindowSetStateObjData {
    char pad0[0x14];
    s32 value14;
} BattleStatusWindowSetStateObjData;

extern BattleStatusWindowSettersObj *battle_status_windows[];
extern BattleStatusWindowSetStateObjData *battle_members[];
extern void *battle_debug_root;

/*
 * Sets `mask` in an actor slot's +0x3E and +0x3C (and flag 0x20000000 in
 * states 4/5); the setter counterpart of battle_status_window_clear_or_latch_mask.
 */
void battle_status_window_setters(s16 index, u16 mask) {
    BattleStatusWindowSettersObj *obj = battle_status_windows[index];

    if (obj == 0) {
        return;
    }
    /* 0x40000000: slot disabled. */
    if (obj->flags & 0x40000000) {
        return;
    }

    switch (obj->state) {
    case 4:
    case 5:
        obj->flags |= 0x20000000;
        break;
    }

    obj = battle_status_windows[index];
    obj->flags3E |= mask;
    obj = battle_status_windows[index];
    obj->flags3C |= mask;
}

/* Starts (mode 1) or ends (modes 2/3) an actor slot's activity; mode 3 falls into 2. */
void battle_status_window_set_activity(s16 index, signed char mode, s32 value1, s32 value2) {
    BattleStatusWindowSettersObj *obj = battle_status_windows[index];

    if (obj == 0) {
        return;
    }
    if (obj->flags & 0x40000000) {
        return;
    }

    switch (mode) {
    case 1:
        if (obj->active != 0) {
            return;
        }
        obj->active = 1;
        obj->mode44 = 1;
        obj->value6E = 0;
        obj->value46 = value1;
        obj->value48 = value2;
        return;
    case 3:
        if (obj->active == 1) {
            obj->flags |= 0x40000000;
        } else {
            ((BattleStatusWindowSetActivityOwner *)obj->owner)->active19 = 1;
        }
    case 2:
        if (obj->active != 1) {
            return;
        }
        obj->mode44 = 2;
        obj->value6E = 0xFF;
        obj->value46 = value1;
        obj->value48 = value2;
        return;
    default:
        return;
    }
}

/* Sets an actor slot's state; state 2 syncs the cached value, 9 sets 0x02000000. */
void battle_status_window_set_state(s16 index, s16 state) {
    BattleStatusWindowSettersObj *obj = battle_status_windows[index];

    if (obj == 0) {
        return;
    }
    if (obj->flags & 0x40000000) {
        return;
    }

    obj->state = state;
    switch (state) {
    case 2:
        if (battle_debug_root == 0) {
            s32 value = battle_members[index]->value14;
            obj = battle_status_windows[index];
            if (obj->value28 != value) {
                obj->value28 = value;
                obj = battle_status_windows[index];
                obj->value20 = (float)value;
            }
        }
        break;
    case 9:
        obj = battle_status_windows[index];
        obj->flags |= 0x02000000;
        break;
    }
}

/* Clears activity fields of all 12 live actor slots. */
void battle_status_window_clear_all_activity(void) {
    s32 i;

    for (i = 0; i < 12; i++) {
        BattleStatusWindowSettersObj *obj = battle_status_windows[i];

        if (obj != 0 && !(obj->flags & 0x40000000)) {
            obj->active = 0;
            obj = battle_status_windows[i];
            obj->flags3E = 0;
            obj = battle_status_windows[i];
            obj->mode44 = 0;
            obj = battle_status_windows[i];
            obj->value6E = 0;
        }
    }
}

/* Clears one actor slot's activity fields. */
void battle_status_window_clear_activity(s16 index) {
    BattleStatusWindowSettersObj *obj;
    s32 offset = index * 4;
    BattleStatusWindowSettersObj **table = battle_status_windows;
    obj = *(BattleStatusWindowSettersObj **)((char *)table + offset);

    if (obj == 0) {
        return;
    }
    if (obj->flags & 0x40000000) {
        return;
    }

    obj->active = 0;
    (*(BattleStatusWindowSettersObj **)((char *)table + offset))->flags3E = 0;
    (*(BattleStatusWindowSettersObj **)((char *)table + offset))->mode44 = 0;
    (*(BattleStatusWindowSettersObj **)((char *)table + offset))->value6E = 0;
}

/* Marks one actor slot active with +0x6E = 0xFF. */
void battle_status_window_mark_active(s16 index) {
    BattleStatusWindowSettersObj *obj;
    s32 offset = index * 4;
    BattleStatusWindowSettersObj **table = battle_status_windows;
    obj = *(BattleStatusWindowSettersObj **)((char *)table + offset);

    if (obj == 0) {
        return;
    }
    if (obj->flags & 0x40000000) {
        return;
    }

    obj->active = 1;
    (*(BattleStatusWindowSettersObj **)((char *)table + offset))->value6E = 0xFF;
    (*(BattleStatusWindowSettersObj **)((char *)table + offset))->mode44 = 0;
}

/* Returns whether actor slot `index` is occupied. */
s32 battle_status_window_exists(s16 index) {
    return battle_status_windows[index] != 0;
}
