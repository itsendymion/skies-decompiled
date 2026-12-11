typedef unsigned short u16;

typedef struct {
    char pad_0[0x46];
    u16 index;
} ShipWeightedRecordSlotBaseChild;

typedef struct {
    char pad_0[0x8];
    ShipWeightedRecordSlotBaseChild *child;
} ShipWeightedRecordSlotBaseState;

extern ShipWeightedRecordSlotBaseState *ship_selected_route;
extern char *ship_scene_buffer;

/* Returns ship_scene_buffer + 4 * (u16 at +0x46 of the active weighted record's
   first entry); battle menus index the result as a record array. */
void *ship_weighted_record_slot_base(void) {
    ShipWeightedRecordSlotBaseState *state = ship_selected_route;
    char *base = ship_scene_buffer;

    return base + (state->child->index << 2);
}
