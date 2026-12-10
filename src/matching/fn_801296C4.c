typedef unsigned char u8;

typedef struct {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    void *handle_24;
} Fn801296C4State;

extern void actor_script_state_create(Fn801296C4State *state);
extern void script_actor_step(void *handle);
extern void actor_script_state_free(void *handle);
extern void route_task_release(Fn801296C4State *state);

void ship_object_lifecycle_step_twin(Fn801296C4State *state)
{
    switch (state->state_19) {
    case 0:
    case 254:
        actor_script_state_create(state);
        state->state_19 = 1;
        break;
    case 1:
        script_actor_step(state->handle_24);
        break;
    case 255:
        actor_script_state_free(state->handle_24);
        route_task_release(state);
        break;
    }
}
