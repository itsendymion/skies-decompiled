typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipOwnerMarkOutputPendingResource {
    u8 pad_00[0x1EC];
    u8 dirty_1EC;
} ShipOwnerMarkOutputPendingResource;

typedef struct ShipOwnerMarkOutputPendingSlot {
    ShipOwnerMarkOutputPendingResource *resource_00;
    s32 pending_04;
    u8 pad_08[0x10];
} ShipOwnerMarkOutputPendingSlot;

typedef struct ShipOwnerMarkOutputPendingOwner {
    u8 pad_00[0x184];
    ShipOwnerMarkOutputPendingSlot slots_184[1];
} ShipOwnerMarkOutputPendingOwner;

__declspec(section ".sdata") extern ShipOwnerMarkOutputPendingOwner *route_owners[];

void ship_owner_mark_output_pending(s32 index, s32 slot)
{
    if (*(ShipOwnerMarkOutputPendingResource **)((u8 *)route_owners[index] + slot * 0x18 + 0x184) == 0) {
        return;
    }
    route_owners[index]->slots_184[slot].pending_04 = 1;
    route_owners[index]->slots_184[slot].resource_00->dirty_1EC = 1;
}
