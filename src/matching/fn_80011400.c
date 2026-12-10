typedef signed char s8;
typedef unsigned int u32;

typedef struct Fn80011400Object {
    char pad0[0x50];
    u32 flags50;
    char pad54[0x9C];
    u32 flagsF0;
    char padF4[0x70];
    float value164;
    char pad168[0x84];
    u32 flags1EC;
} Fn80011400Object;

typedef struct Fn80011400Child {
    char pad0[0x4C];
    Fn80011400Object *object;
} Fn80011400Child;

typedef struct Fn80011400Entry {
    char pad0[0x24];
    Fn80011400Child *child;
} Fn80011400Entry;

extern Fn80011400Entry *battle_character_find_by_id(s8 index);
extern float lbl_803481B8;

/* Stops one actor (speed 0, flag 0x20000000). Returns 1 only when an
   unflagged actor was stopped; flag 0x40000 at +0x50 blocks the stop. */
int battle_actor_stop(int arg0, int arg1) {
    Fn80011400Entry *entry = battle_character_find_by_id((s8)arg0);

    if (entry == 0) {
        return 0;
    } else {
        Fn80011400Object *obj = entry->child->object;

        if (obj->flags50 & 0x40000) {
            return 0;
        }

        if (obj->flagsF0 & 0x80000000u) {
            if ((s8)arg1 != 0) {
                int ret = 0;

                obj->value164 = lbl_803481B8;
                obj->flags1EC |= 0x20000000;
                return ret;
            }
            return 0;
        }

        obj->value164 = lbl_803481B8;
        obj->flags1EC |= 0x20000000;
        return 1;
    }
}
