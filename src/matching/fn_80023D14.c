typedef void (*Callback)(void);

typedef struct Descriptor {
    unsigned char pad[0x24];
    int* value;
} Descriptor;

extern void* task_layer4;
extern Descriptor* battle_menu_display_task_ptr;

extern Descriptor* task_set_task(void* context, Callback callback);
extern void battle_menu_display_task(void);
extern int* arena_allocate_tracked(int size);

/* Creates the category-selection resource task (battle_menu_display_task) under
   task_layer4 with a one-word payload at +0x24 holding `value` (callers
   pass a configuration pointer). */
void battle_menu_display_create_task(int value) {
    battle_menu_display_task_ptr = task_set_task(task_layer4, battle_menu_display_task);
    battle_menu_display_task_ptr->value = arena_allocate_tracked(4);
    *battle_menu_display_task_ptr->value = value;
}
