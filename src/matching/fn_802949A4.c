typedef signed int s32;
typedef float f32;
extern f32 motion_link_blend;
extern void motion_select_dispatch_record(s32 mode);
extern void motion_setup_active_record(void *item, f32 value);
typedef struct Pair { void *first; void *second; f32 first_value; f32 second_value; } Pair;
void motion_setup_linked_records(Pair *pair, f32 value) {
    motion_select_dispatch_record(1);
    motion_setup_active_record(pair->second, pair->second_value);
    motion_select_dispatch_record(0);
    motion_setup_active_record(pair->first, pair->first_value);
    motion_link_blend = value;
}
