typedef unsigned char u8;

typedef struct FieldMenuCreateOpenerTaskTask {
    u8 pad_00[0x24];
    void *payload_24;
} FieldMenuCreateOpenerTaskTask;

extern void *task_layer1;
extern FieldMenuCreateOpenerTaskTask *lbl_80347114;
extern int lbl_80347104;
extern int *lbl_80347100;
extern int field_menu_allowed;
extern int lbl_803473E0;
extern int field_menu_open;

extern FieldMenuCreateOpenerTaskTask *task_create_after_parent(void *parent, void (*callback)(void));
extern void *arena_allocate_tracked(int size);
extern void field_menu_opener_task(void);

void field_menu_create_opener_task(void)
{
    lbl_80347114 = task_create_after_parent(task_layer1, field_menu_opener_task);
    lbl_80347114->payload_24 = arena_allocate_tracked(4);
    field_menu_allowed = 1;
    lbl_803473E0 = 1;
    field_menu_open = 0;
    lbl_80347100 = &lbl_80347104;
}
