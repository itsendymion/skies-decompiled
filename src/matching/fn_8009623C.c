typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn8009623CChild {
    u8 pad0[0x14];
    s16 flags;
} Fn8009623CChild;

typedef struct Fn8009623CParent {
    u8 pad0[0x108];
    Fn8009623CChild *child;
    u8 pad10c[0x20];
    s16 state;
} Fn8009623CParent;

/* Setup-table entry (camera_kind_setup_handlers[0/14]): flags the target resource
   (0x8000) and sets motion mode word 7. */
void camera_kind0_setup(Fn8009623CParent *arg0) {
    Fn8009623CChild *child = arg0->child;

    if (child != 0) {
        s16 flags = child->flags;
        child->flags = flags | 0x8000;
    }
    arg0->state = 7;
}
