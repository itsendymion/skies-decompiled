typedef unsigned short u16;

typedef struct ValueAt12 {
    char pad00[0x12];
    u16 value;
} ValueAt12;

/*
 * Returns whether the u16 at +0x12 of the item equals 1; the first argument
 * is ignored (callback signature).
 */
int collision_callback_id_is_one(void *unused, ValueAt12 *item) {
    (void)unused;
    return item->value == 1;
}
