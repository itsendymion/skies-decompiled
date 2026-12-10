extern void words_copy_block(void* destination, const void* source, unsigned int length);

/* Route callback 1 of the route slot task ship_route_slot_task: same copy as
   ship_route_callback_copy_transform (0x24 bytes at +0x38 from the object at (+0x1D8)->+0x08). */
void ship_route_slot_route_callback(void* object) {
    unsigned char* bytes = object;
    unsigned char* owner = *(unsigned char**)(bytes + 0x1D8);
    unsigned char* source = *(unsigned char**)(owner + 8);
    words_copy_block(bytes + 0x38, source + 0x38, 0x24);
}
