typedef unsigned char u8;

typedef struct Outer {
    u8 pad_00[0x23C];
    u8* inner_23C;
} Outer;

extern void ship_record_reset(void* object);

/* Callback registered by ship_actor_task_work_block through ship_route_owner_register: re-initialises
   the sub-state at +0xF0 of the actor's 0xAF0-byte work block. */
void ship_escort_reinit_route(Outer* object) {
    ship_record_reset(object->inner_23C + 0xF0);
}
