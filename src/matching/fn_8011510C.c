typedef void (*Callback)(void);
extern void collision_push_floor_open(void);
extern void collision_push_floor_blocked(void);
extern void collision_push_scan_core(void*, void*, void*, void*, Callback, Callback);

/*
 * Collision push-out scan (collision_push_scan_core) with the accept callbacks swapped
 * (collision_push_floor_blocked, collision_push_floor_open). Callers use the s32 result left in r3.
 */
void collision_push_scan_swapped(void* first, void* second, void* third, void* fourth) {
    collision_push_scan_core(first, second, third, fourth, collision_push_floor_blocked, collision_push_floor_open);
}
