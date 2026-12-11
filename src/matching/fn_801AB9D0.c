typedef signed short s16;

typedef struct ShopCreateBackdropTaskChild {
    char pad_00[4];
    char field_04;
} ShopCreateBackdropTaskChild;

typedef struct ShopCreateBackdropTaskObj {
    char pad_00[0x24];
    ShopCreateBackdropTaskChild *field_24;
} ShopCreateBackdropTaskObj;

extern char party_derived_stats[];
extern void shop_backdrop_task(ShopCreateBackdropTaskObj *);
extern ShopCreateBackdropTaskObj *task_create_at_head(void *, void (*)(ShopCreateBackdropTaskObj *));
extern ShopCreateBackdropTaskChild *arena_allocate_counted_flagged_list0(int heap, int size);

/* Creates the tiled backdrop task (callback shop_backdrop_task) with a 6-byte
 * payload.
 */
ShopCreateBackdropTaskObj *shop_create_backdrop_task(void *arg0) {
    ShopCreateBackdropTaskObj *obj = task_create_at_head(arg0, shop_backdrop_task);

    obj->field_24 = arena_allocate_counted_flagged_list0(1, 6);
    obj->field_24->field_04 = *(s16 *)(party_derived_stats + 0x2D0);
    return obj;
}
