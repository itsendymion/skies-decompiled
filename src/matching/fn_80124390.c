extern void words_copy_block(void* destination, const void* source, unsigned int length);

/* Route callback 1 of the actor task ship_actor_task_work_block: copies the 0x24-byte
   block at +0x38 from the object linked at (+0x1D8)->+0x08. */
void ship_route_callback_copy_transform(void* object) {
    unsigned char* bytes = object;
    unsigned char* owner = *(unsigned char**)(bytes + 0x1D8);
    unsigned char* source = *(unsigned char**)(owner + 8);
    words_copy_block(bytes + 0x38, source + 0x38, 0x24);
}
