typedef struct Owner8015271C {
    char pad_00[0x6C];
    void *handle_6C;
} Owner8015271C;

extern void ship_emitter_free(void *handle);

void ship_display_control_release_emitter(Owner8015271C *owner) {
    if (owner->handle_6C != 0) {
        ship_emitter_free(owner->handle_6C);
        owner->handle_6C = 0;
    }
}
