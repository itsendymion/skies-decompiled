typedef struct ShipDisplayControlReleaseEmitterOwner {
    char pad_00[0x6C];
    void *handle_6C;
} ShipDisplayControlReleaseEmitterOwner;

extern void ship_emitter_free(void *handle);

void ship_display_control_release_emitter(ShipDisplayControlReleaseEmitterOwner *owner) {
    if (owner->handle_6C != 0) {
        ship_emitter_free(owner->handle_6C);
        owner->handle_6C = 0;
    }
}
