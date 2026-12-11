typedef unsigned long size_t;

typedef struct {
    char pad_0[0x14];
    void *field_14;
    void *field_18;
    char field_1C[0x40];
    char field_5C[0x40];
} ShipOwnerBindMatricesState;

ShipOwnerBindMatricesState *route_owners[2];

extern void *memcpy(void *dest, const void *src, size_t count);

/*
 * Binds two 4x4 matrices to owner `index`, first saving the previously bound
 * matrices (or the new ones on first use) into the owner's copies at +0x1C/+0x5C.
 */
void ship_owner_bind_matrices(int index, void *arg1, void *arg2) {
    ShipOwnerBindMatricesState *state = route_owners[index];
    void *old = state->field_14;

    if (old != 0) {
        memcpy(state->field_1C, old, 0x40);
        state = route_owners[index];
        memcpy(state->field_5C, state->field_18, 0x40);
    } else {
        memcpy(state->field_1C, arg1, 0x40);
        state = route_owners[index];
        memcpy(state->field_5C, arg2, 0x40);
    }

    state = route_owners[index];
    state->field_14 = arg1;
    state = route_owners[index];
    state->field_18 = arg2;
}
