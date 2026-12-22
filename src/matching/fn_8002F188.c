typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleActorCollectFlagsInner {
    s8 value_00;
    unsigned char pad_01[0xF3];
    u32 result_F4;
    unsigned char pad_F8[0xE4];
    void *resource_1DC;
} BattleActorCollectFlagsInner;

typedef struct BattleActorCollectFlagsMiddle {
    unsigned char pad_00[0x3C];
    u32 flags_3C;
    unsigned char pad_40[0x0C];
    BattleActorCollectFlagsInner *inner_4C;
} BattleActorCollectFlagsMiddle;

typedef struct BattleActorCollectFlagsRoot {
    unsigned char pad_00[0x24];
    BattleActorCollectFlagsMiddle *middle_24;
} BattleActorCollectFlagsRoot;

extern struct BattleActorCollectFlagsGlobal {
    unsigned char pad_00[0x24];
    BattleActorCollectFlagsMiddle *middle_24;
} *battle_debug_root;

extern int battle_slot_status_bits(s8 value, int mask);

/* ORs response bits (0x80000000..0x01000000) into *result for the actor under
   root->+0x24->+0x4C and caches the word in the actor's +0xF4. The source is
   per-actor flags (battle_slot_status_bits) when resource_1DC is set, else global flags. */
void battle_actor_collect_flags(BattleActorCollectFlagsRoot *root, s32 *result)
{
    BattleActorCollectFlagsInner *inner = root->middle_24->inner_4C;
    int value = inner->value_00;

    /* battle_slot_status_bits: battle_members[value]->+0x1C & mask (0 if index >= 12). */
    if (inner->resource_1DC != 0) {
        if (battle_slot_status_bits(value, 1) != 0) {
            *result |= 0x80000000;
        }
        if (battle_slot_status_bits(value, 4) != 0) {
            *result |= 0x40000000;
        }
        if (battle_slot_status_bits(value, 8) != 0) {
            *result |= 0x20000000;
        }
        if (battle_slot_status_bits(value, 0x40) != 0) {
            *result |= 0x08000000;
        }
    } else {
        if ((battle_debug_root->middle_24->flags_3C & 0x20000) != 0) {
            *result |= 0x80000000;
        }
        if ((battle_debug_root->middle_24->flags_3C & 0x10000) != 0) {
            *result |= 0x40000000;
        }
        if ((battle_debug_root->middle_24->flags_3C & 0x8000) != 0) {
            if ((battle_debug_root->middle_24->flags_3C & 0x100) != 0) {
                /* With 0x100 set, only odd actor indices receive 0x20000000. */
                if (inner->value_00 % 2 != 0) {
                    *result |= 0x20000000;
                }
            } else {
                *result |= 0x20000000;
            }
        }
        if ((battle_debug_root->middle_24->flags_3C & 0x2000) != 0) {
            *result |= 0x08000000;
        }
        if ((battle_debug_root->middle_24->flags_3C & 0x1000) != 0) {
            *result |= 0x04000000;
        }
        if ((battle_debug_root->middle_24->flags_3C & 0x800) != 0) {
            *result |= 0x01000000;
        }
    }

    inner->result_F4 = *result;
}
