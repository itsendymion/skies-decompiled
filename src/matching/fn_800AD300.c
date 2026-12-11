typedef struct ParticleBurstCallback13Leaf {
    unsigned char pad0[0x6C];
    unsigned int value_6c;
} ParticleBurstCallback13Leaf;

typedef struct ParticleBurstCallback13Mid {
    unsigned char pad0[0x10];
    ParticleBurstCallback13Leaf *leaf_10;
} ParticleBurstCallback13Mid;

typedef struct ParticleBurstCallback13Owner {
    unsigned char pad0[0x1C8];
    ParticleBurstCallback13Mid *mid_1c8;
    unsigned char pad1[0x30];
    unsigned short value_1fc;
} ParticleBurstCallback13Owner;

typedef struct ParticleBurstCallback13Obj {
    unsigned char pad0[0x19];
    unsigned char flag_19;
    unsigned char pad1[0x0A];
    ParticleBurstCallback13Owner *owner_24;
} ParticleBurstCallback13Obj;

/* Route callback slot 13 of the particle burst task (particle_burst_emitter_task): loads
 * owner +0x1FC from input word +0x6C (0xFFFF when zero) and sets state 1. */
void particle_burst_callback13(ParticleBurstCallback13Obj *obj) {
    ParticleBurstCallback13Owner *owner = obj->owner_24;
    unsigned int value = (unsigned int)-1;
    unsigned int next;

    if ((next = owner->mid_1c8->leaf_10->value_6c) != 0) {
        value = next;
    }

    owner->value_1fc = value;
    obj->flag_19 = 1;
}
