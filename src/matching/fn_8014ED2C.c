extern void ship_record_reset(void* object);

/*
 * Reset callback registered by ship_shp_task: clears the work block's
 * +0x7C word and reinitialises its state at +0x214.
 */
void ship_route_reset_callback(void* object) {
    unsigned char* state = *(unsigned char**)((unsigned char*)object + 0x23C);
    *(unsigned int*)(state + 0x7C) = 0;
    ship_record_reset(state + 0x214);
}
