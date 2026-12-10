typedef struct Fn801B6400Target {
    char pad_0[0x4c];
    void *value;
} Fn801B6400Target;

typedef struct Fn801B6400Node {
    char pad_0[0x28];
    Fn801B6400Target *target;
} Fn801B6400Node;

typedef struct Fn801B6400Inner {
    char pad_0[0x214];
    Fn801B6400Node *node;
} Fn801B6400Inner;

typedef struct Fn801B6400Root {
    char pad_0[0x24];
    Fn801B6400Inner *inner;
} Fn801B6400Root;

extern Fn801B6400Root *shop_screen_task;

/* Sets the text pointer drawn by the description window (shop_description_window_task)
 * when that window exists.
 */
void shop_set_description_text(void *value) {
    Fn801B6400Node *node = shop_screen_task->inner->node;

    if (node == 0) {
        return;
    }

    node->target->value = value;
}
