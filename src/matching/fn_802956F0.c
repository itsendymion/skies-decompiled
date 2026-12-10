typedef float f32;

extern void motion_select_dispatch_record(int value);
extern void motion_setup_active_record(void *object, f32 value);

void motion_setup_first_record(void *object, f32 value) {
    motion_select_dispatch_record(0);
    motion_setup_active_record(object, value);
}
