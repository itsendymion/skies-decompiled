typedef unsigned short u16;

typedef struct {
    char pad_0[0x46];
    u16 index;
} Fn801298CCChild;

typedef struct {
    char pad_0[0x8];
    Fn801298CCChild *child;
} Fn801298CCState;

extern Fn801298CCState *ship_selected_route;
extern char *ship_scene_buffer;

/* Returns ship_scene_buffer + 4 * (u16 at +0x46 of the active weighted record's
   first entry); battle menus index the result as a record array. */
void *ship_weighted_record_slot_base(void) {
    Fn801298CCState *state = ship_selected_route;
    char *base = ship_scene_buffer;

    return base + (state->child->index << 2);
}
