typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct OwnerRegistration {
    void *resource;
    void *primary;
    void *callback; /* called by ship_owner_update_frame with `primary` */
    u32 value;
    void *secondary;
} OwnerRegistration;

extern OwnerRegistration *route_owners[2];

void *field_index_spawned_object(u32 key);
u32 ship_resource_name_prefix_class(void *data);
void ship_record_init(void *self, u32 id, s32 value);
void ship_route_owner_effect_slot(void *state, s32 index, u32 value, void *resource);

void ship_route_owner_register(s32 index, void *primary, void *secondary, void *callback)
{
    void *resource = field_index_spawned_object(*(u16 *)((u8 *)primary + 0x17A));

    route_owners[index]->resource = resource;
    route_owners[index]->primary = primary;
    route_owners[index]->callback = callback;
    route_owners[index]->value = ship_resource_name_prefix_class(primary);
    route_owners[index]->secondary = secondary;

    ship_record_init(secondary, *(u16 *)((u8 *)primary + 0x17A), index);
    ship_route_owner_effect_slot((u8 *)route_owners[index] + 0x604, index,
                ship_resource_name_prefix_class(primary), resource);
}
