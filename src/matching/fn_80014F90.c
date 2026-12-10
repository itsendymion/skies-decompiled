typedef unsigned int u32;

typedef struct UnknownSubSub {
    char pad0[0x50];
    u32 flags;
} UnknownSubSub;

typedef struct UnknownSub {
    char pad0[0x4c];
    UnknownSubSub *sub;
} UnknownSub;

typedef struct UnknownObj {
    char pad0[0x24];
    UnknownSub *sub;
} UnknownObj;

extern UnknownObj *battle_character_find_by_id(int index);
extern void battle_slot_dispatch_missing_capabilities(int index);

/* For state indices 4..11 (arg0 != 0) or 0..3, calls battle_slot_dispatch_missing_capabilities on every
   existing object whose state flags +0x50 lack 0x01000000. */
void battle_slot_group_dispatch_capabilities(unsigned char arg0) {
    signed char end;
    int start;
    int start_temp;
    int end_temp;

    if (arg0 != 0) {
        start_temp = 4;
        end_temp = 12;
    } else {
        start_temp = 0;
        end_temp = 4;
    }

    start = start_temp;
    end = end_temp;

    while ((signed char)start < end) {
        UnknownObj *obj = battle_character_find_by_id(start);

        if (obj != 0 && !(obj->sub->sub->flags & 0x1000000)) {
            battle_slot_dispatch_missing_capabilities(start);
        }

        start++;
    }
}
