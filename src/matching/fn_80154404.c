typedef unsigned char u8;
typedef signed int s32;

typedef struct ShipRecordsClearPendingFlagsChild {
    u8 pad_000[0x1EC];
    u8 state_1EC;
} ShipRecordsClearPendingFlagsChild;

typedef struct ShipRecordsClearPendingFlagsSlot {
    ShipRecordsClearPendingFlagsChild *child;
    void *field_004;
    u8 pad_008[0x10];
} ShipRecordsClearPendingFlagsSlot;

typedef struct ShipRecordsClearPendingFlagsRoot {
    u8 pad_000[0x184];
    ShipRecordsClearPendingFlagsSlot first[8];
    ShipRecordsClearPendingFlagsSlot second[32];
} ShipRecordsClearPendingFlagsRoot;

extern ShipRecordsClearPendingFlagsRoot *route_owners[2];

void ship_records_clear_pending_flags(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (route_owners[0]->first[i].child != 0) {
            route_owners[0]->first[i].field_004 = 0;
            route_owners[0]->first[i].child->state_1EC = 0;
        }
        if (route_owners[1]->first[i].child != 0) {
            route_owners[1]->first[i].field_004 = 0;
            route_owners[1]->first[i].child->state_1EC = 0;
        }
    }

    for (i = 0; i < 32; i++) {
        if (route_owners[0]->second[i].child != 0) {
            route_owners[0]->second[i].field_004 = 0;
            route_owners[0]->second[i].child->state_1EC = 0;
        }
        if (route_owners[1]->second[i].child != 0) {
            route_owners[1]->second[i].field_004 = 0;
            route_owners[1]->second[i].child->state_1EC = 0;
        }
    }
}
