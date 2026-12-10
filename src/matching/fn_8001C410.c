typedef signed short s16;
typedef unsigned int u32;

typedef struct Entry8001C410 {
    char pad0[2];
    s16 type;
    char pad4[4];
    u32 flags;
    char padC[0xC];
} Entry8001C410;

typedef struct Level38001C410 {
    char pad0[0xC];
    Entry8001C410 *entries;
} Level38001C410;

typedef struct Level28001C410 {
    char pad0[0x30];
    Level38001C410 *level3;
} Level28001C410;

typedef struct Level18001C410 {
    char pad0[0x10];
    Level28001C410 *level2;
    char pad14[0x30];
    unsigned char state44;
} Level18001C410;

typedef struct Outer8001C410 {
    char pad0[0x24];
    Level18001C410 *level1;
} Outer8001C410;

static inline s16 find_index_8001C410(Entry8001C410 *entry) {
    s16 index = 0;

    for (;;) {
        s16 type = entry->type;

        if (type == 3) {
            break;
        }

        if (type == 0) {
            return index;
        }

        entry++;
        index++;
    }

    return -1;
}

void battle_object_set_mode_from_record(Outer8001C410 *obj) {
    Level18001C410 *level1 = obj->level1;
    Level28001C410 *level2 = level1->level2;
    Level38001C410 *level3 = level2->level3;
    Entry8001C410 *first = level3->entries;
    s16 index = find_index_8001C410(first);
    u32 flags = first[index].flags;

    if ((flags & 0x40000) != 0) {
        level1->state44 = 4;
    }
}
