typedef struct ShipOwnersResetWorkBlocksOwner {
    char pad_00[0x10];
    void* object_10;
} ShipOwnersResetWorkBlocksOwner;

extern ShipOwnersResetWorkBlocksOwner* route_owners[2];
extern void ship_record_reset_frame_fields(void* object);

void ship_owners_reset_work_blocks(void) {
    ship_record_reset_frame_fields(route_owners[0]->object_10);
    ship_record_reset_frame_fields(route_owners[1]->object_10);
}
