typedef unsigned char u8;

typedef struct {
    u8 pad[0x1fb];
    u8 field_1fb;
} ChildFlagRecord;

typedef struct {
    u8 pad_0[0x19];
    u8 field_19;
    u8 pad_1a[0xa];
    ChildFlagRecord *field_24;
} ParentFlagRecord;

/* Route callback slot 13 (model_particle_emitter_task): sets the owner's pending byte
 * +0x1FB and puts the task in state 1. */
void particle_emitter_callback13(ParentFlagRecord *arg0) {
    ChildFlagRecord *child = arg0->field_24;
    child->field_1fb = 1;
    arg0->field_19 = 1;
}
