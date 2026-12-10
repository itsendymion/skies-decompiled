typedef struct Fn800AD300Leaf {
    unsigned char pad0[0x6C];
    unsigned int value_6c;
} Fn800AD300Leaf;

typedef struct Fn800AD300Mid {
    unsigned char pad0[0x10];
    Fn800AD300Leaf *leaf_10;
} Fn800AD300Mid;

typedef struct Fn800AD300Owner {
    unsigned char pad0[0x1C8];
    Fn800AD300Mid *mid_1c8;
    unsigned char pad1[0x30];
    unsigned short value_1fc;
} Fn800AD300Owner;

typedef struct Fn800AD300Obj {
    unsigned char pad0[0x19];
    unsigned char flag_19;
    unsigned char pad1[0x0A];
    Fn800AD300Owner *owner_24;
} Fn800AD300Obj;

/* Route callback slot 13 of the particle burst task (particle_burst_emitter_task): loads
 * owner +0x1FC from input word +0x6C (0xFFFF when zero) and sets state 1. */
void particle_burst_callback13(Fn800AD300Obj *obj) {
    Fn800AD300Owner *owner = obj->owner_24;
    unsigned int value = (unsigned int)-1;
    unsigned int next;

    if ((next = owner->mid_1c8->leaf_10->value_6c) != 0) {
        value = next;
    }

    owner->value_1fc = value;
    obj->flag_19 = 1;
}
