extern void render_texture_select_list(void* object);

/* Binds `object` into the render state with render_texture_select_list when it and its
   +4 word are non-null. */
void battle_object_bind_texture_list(void* object) {
    if (object != 0 && *(void**)((unsigned char*)object + 4) != 0) {
        render_texture_select_list(object);
    }
}
