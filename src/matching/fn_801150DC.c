typedef void (*Callback)(void);
extern void collision_push_floor_open(void);
extern void collision_push_floor_blocked(void);
extern void collision_push_scan_core(void*, void*, void*, void*, Callback, Callback);

/*
 * Collision push-out scan (collision_push_scan_core) with accept callbacks collision_push_floor_open then
 * collision_push_floor_blocked. Callers use the s32 result that retail leaves in r3.
 */
void collision_push_scan(void* first, void* second, void* third, void* fourth) {
    collision_push_scan_core(first, second, third, fourth, collision_push_floor_open, collision_push_floor_blocked);
}
