typedef unsigned char u8;

typedef struct FieldMenuCreateOpenerTaskTask {
    u8 pad_00[0x24];
    void *payload_24;
} FieldMenuCreateOpenerTaskTask;

extern void *task_layer1;
extern FieldMenuCreateOpenerTaskTask *field_menu_opener;
extern int field_menu_no_request;
extern int *field_menu_archive_request;
extern int field_menu_allowed;
extern int field_menu_open_enabled;
extern int field_menu_open;

extern FieldMenuCreateOpenerTaskTask *task_create_after_parent(void *parent, void (*callback)(void));
extern void *arena_allocate_tracked(int size);
extern void field_menu_opener_task(void);

void field_menu_create_opener_task(void)
{
    field_menu_opener = task_create_after_parent(task_layer1, field_menu_opener_task);
    field_menu_opener->payload_24 = arena_allocate_tracked(4);
    field_menu_allowed = 1;
    field_menu_open_enabled = 1;
    field_menu_open = 0;
    field_menu_archive_request = &field_menu_no_request;
}
