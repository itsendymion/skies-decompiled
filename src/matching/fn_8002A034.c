typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleStatusWindowBuildEntriesEntry {
    char pad0[0x1A];
    s16 state;
    char pad1[2];
    s16 mode;
    char pad2[2];
    u8 id;
    char pad3[1];
} BattleStatusWindowBuildEntriesEntry;

typedef struct BattleStatusWindowBuildEntriesObject {
    char pad0[8];
    s32 active;
    char padC[4];
    s16 state;
    s16 mode;
    char pad14[0x28];
    u16 flags3C;
    u16 flags3E;
    u16 flags40;
    char pad42[0x2A];
    s16 value6C;
    char pad6E[0x2E];
    BattleStatusWindowBuildEntriesEntry entries[8];
} BattleStatusWindowBuildEntriesObject;

u8 battle_status_window_build_entries(BattleStatusWindowBuildEntriesObject *object, s32 enabled) {
    BattleStatusWindowBuildEntriesEntry *entry = object->entries;
    s16 mode = 0;
    u8 count = 0;
    u16 flags;

    if (enabled != 0) {
        if (object->state < 4 && object->active == 0) {
            object->flags3C &= 2;
        }
        if (object->mode != 4 && object->mode != 5) {
            flags = object->flags3C;
        } else {
            flags = object->flags3E;
            if (flags != 0) {
                mode = 1;
            }
        }

        if (flags & 1) {
            entry[count].state = 0;
            if (object->flags40 & 1) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 2) {
            entry[count].state = 1;
            if (object->flags40 & 2) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 4) {
            entry[count].state = 2;
            if (object->flags40 & 4) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 8) {
            entry[count].state = 3;
            if (object->flags40 & 8) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 0x10) {
            entry[count].state = 4;
            if (object->flags40 & 0x10) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 0x20) {
            entry[count].state = 5;
            if (object->flags40 & 0x20) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 0x40) {
            entry[count].state = 6;
            if (object->flags40 & 0x40) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 0x80) {
            entry[count].state = 7;
            if (object->flags40 & 0x80) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 0x100) {
            entry[count].state = 8;
            if (object->flags40 & 0x100) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 0x200) {
            entry[count].state = 9;
            if (object->flags40 & 0x200) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
        if (flags & 0x400) {
            entry[count].state = 10;
            if (object->flags40 & 0x400) {
                entry[count].id = (u8)object->value6C;
                entry[count].mode = 2;
            } else {
                entry[count].id = 0xFF;
                entry[count].mode = mode;
            }
            count++;
            if (count >= 8) return 8;
        }
    } else {
        entry[0].state = 0xB;
        entry[0].id = 0xFF;
        entry[0].mode = 3;
        count = 1;
    }

    {
        u8 i;
        for (i = count; i < 8; i++) {
            entry[i].state = -1;
        }
    }
    if (object->value6C <= 0) {
        object->flags40 = 0;
    }
    return count;
}
