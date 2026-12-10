typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn801545ACResource {
    u8 pad_00[0x1EC];
    u8 dirty_1EC;
} Fn801545ACResource;

typedef struct Fn801545ACSlot {
    Fn801545ACResource *resource_00;
    s32 pending_04;
    u8 pad_08[0x10];
} Fn801545ACSlot;

typedef struct Fn801545ACOwner {
    u8 pad_00[0x184];
    Fn801545ACSlot slots_184[1];
} Fn801545ACOwner;

__declspec(section ".sdata") extern Fn801545ACOwner *route_owners[];

void ship_owner_mark_output_pending(s32 index, s32 slot)
{
    if (*(Fn801545ACResource **)((u8 *)route_owners[index] + slot * 0x18 + 0x184) == 0) {
        return;
    }
    route_owners[index]->slots_184[slot].pending_04 = 1;
    route_owners[index]->slots_184[slot].resource_00->dirty_1EC = 1;
}
