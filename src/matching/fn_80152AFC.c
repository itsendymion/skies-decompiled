typedef unsigned char u8;

typedef struct Owner Owner;
typedef struct Child Child;

extern void ship_state_header_clear(void *);

static inline void *OwnerResource(Owner *owner)
{
    return *(void **)((u8 *)owner + 0x6C);
}

static inline Child *OwnerChild(Owner *owner)
{
    return *(Child **)((u8 *)owner + 0x28);
}

static inline u8 *ChildPayload(Child *child)
{
    return *(u8 **)((u8 *)child + 0x24);
}

void ship_cannon_display_reset(Owner *owner)
{
    void *resource = OwnerResource(owner);

    if (resource != 0) {
        ship_state_header_clear(resource);
    }

    if (OwnerChild(owner) != 0) {
        ChildPayload(OwnerChild(owner))[0x1EC] = 0;
        ChildPayload(OwnerChild(owner))[0x1EF] = 0;
    }
}
