typedef unsigned int u32;

typedef struct GlobalState {
    char pad[0x6c];
    u32 flags;
} GlobalState;

extern GlobalState battle_state;

extern void battle_slot_group_dispatch_capabilities(int arg0);
extern void battle_members_copy_colours(void);

/* Unless battle_state flag 0x10000000 is set, refreshes slots 0..3 and
   4..11 (battle_slot_group_dispatch_capabilities) and the twelve-slot field (battle_members_copy_colours). */
void battle_slots_refresh_unless_suppressed(void) {
    if (!(battle_state.flags & 0x10000000)) {
        battle_slot_group_dispatch_capabilities(0);
        battle_slot_group_dispatch_capabilities(1);
        battle_members_copy_colours();
    }
}
