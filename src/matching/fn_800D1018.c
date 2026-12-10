/* Route callback kind 0xD registered by field_ship_actor_setup: copies the word at
 * arg1 + 0xC0 into the task route's +0xC0 and returns the task. */
void *route_callback_copy_heading(void *arg0, void *arg1) {
    int value = *(int *)((char *)arg1 + 0xC0);
    void *target = *(void **)((char *)arg0 + 0x24);
    *(int *)((char *)target + 0xC0) = value;
    return arg0;
}
