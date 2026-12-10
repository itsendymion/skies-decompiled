typedef struct AdapterState {
    unsigned char pad[0x34];
    void* handle;
    float value;
} AdapterState;

extern void fog_set_linear(void* handle, float value);

/*
 * Submit the stored packed colour (+0x34) and scale (+0x38) through
 * fog_set_linear.
 */
void battle_object_submit_glow(AdapterState* state) {
    fog_set_linear(state->handle, state->value);
}
