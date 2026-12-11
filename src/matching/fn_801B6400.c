typedef struct ShopSetDescriptionTextTarget {
    char pad_0[0x4c];
    void *value;
} ShopSetDescriptionTextTarget;

typedef struct ShopSetDescriptionTextNode {
    char pad_0[0x28];
    ShopSetDescriptionTextTarget *target;
} ShopSetDescriptionTextNode;

typedef struct ShopSetDescriptionTextInner {
    char pad_0[0x214];
    ShopSetDescriptionTextNode *node;
} ShopSetDescriptionTextInner;

typedef struct ShopSetDescriptionTextRoot {
    char pad_0[0x24];
    ShopSetDescriptionTextInner *inner;
} ShopSetDescriptionTextRoot;

extern ShopSetDescriptionTextRoot *shop_screen_task;

/* Sets the text pointer drawn by the description window (shop_description_window_task)
 * when that window exists.
 */
void shop_set_description_text(void *value) {
    ShopSetDescriptionTextNode *node = shop_screen_task->inner->node;

    if (node == 0) {
        return;
    }

    node->target->value = value;
}
