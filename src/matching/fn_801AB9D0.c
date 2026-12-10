typedef signed short s16;

typedef struct Fn801AB9D0Child {
    char pad_00[4];
    char field_04;
} Fn801AB9D0Child;

typedef struct Fn801AB9D0Obj {
    char pad_00[0x24];
    Fn801AB9D0Child *field_24;
} Fn801AB9D0Obj;

extern char party_derived_stats[];
extern void shop_backdrop_task(Fn801AB9D0Obj *);
extern Fn801AB9D0Obj *task_create_at_head(void *, void (*)(Fn801AB9D0Obj *));
extern Fn801AB9D0Child *arena_allocate_counted_flagged_list0(int heap, int size);

/* Creates the tiled backdrop task (callback shop_backdrop_task) with a 6-byte
 * payload.
 */
Fn801AB9D0Obj *shop_create_backdrop_task(void *arg0) {
    Fn801AB9D0Obj *obj = task_create_at_head(arg0, shop_backdrop_task);

    obj->field_24 = arena_allocate_counted_flagged_list0(1, 6);
    obj->field_24->field_04 = *(s16 *)(party_derived_stats + 0x2D0);
    return obj;
}
