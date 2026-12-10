typedef unsigned char u8;

typedef struct Inner {
    unsigned char pad0[0x19];
    u8 state;
} Inner;

typedef struct Owner {
    unsigned char pad0[0x19];
    u8 state;
    unsigned char pad1[0xA];
    struct Container *container;
} Owner;

typedef struct Container {
    unsigned char pad0[0x25C];
    Inner *inner;
} Container;

void emitter_inner_start(Owner *owner) {
    Inner *inner;
    owner->state = 1;
    inner = owner->container->inner;
    if (inner->state == 1) {
        inner->state = 2;
    }
}
