typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipRecordInitSub {
    char pad[0x24];
} ShipRecordInitSub;

typedef struct ShipRecordInitData {
    char pad_00[0x1E4];
    void *field_1e4;
} ShipRecordInitData;

typedef struct ShipRecordInitResource {
    char pad_00[0x24];
    ShipRecordInitData *data;
} ShipRecordInitResource;

typedef struct ShipRecordInitSelf {
    ShipRecordInitResource *resource;
    ShipRecordInitData *data;
    void *field_08;
    u16 field_0c;
    u16 field_0e;
    char pad_10[0x94C];
    ShipRecordInitSub sub[2];
    u32 field_9a4;
} ShipRecordInitSelf;

extern void *memset(void *dest, int value, unsigned long count);
extern ShipRecordInitResource *field_index_spawned_object(u32 id);
extern u16 ship_resource_name_prefix_class(ShipRecordInitData *data);
extern void ship_attachment_init(ShipRecordInitSub *sub);

/* Initialises a 0xA00-byte ship-battle record for resource id `id`: resolved
 * resource/data, name-prefix class (+0x0C), owner index (+0x0E) and the two
 * 0x24-byte attachment sub-states at +0x95C/+0x980. */
void ship_record_init(ShipRecordInitSelf *self, u32 id, int value) {
    ShipRecordInitResource *resource;
    ShipRecordInitData *data;
    int i;

    resource = field_index_spawned_object(id);
    data = resource->data;
    memset(self, 0, 0xA00);
    self->resource = resource;
    self->data = data;
    self->field_08 = data->field_1e4;
    /* name-prefix class (0 or 1) */
    self->field_0c = ship_resource_name_prefix_class(data);
    /* owner index; ship_record_build_transform uses it to index route_owners */
    self->field_0e = value;

    /* `resource` is reused as a byte cursor over the two sub-states */
    resource = (ShipRecordInitResource *)self;
    for (i = 0; i < 2; i++) {
        ship_attachment_init((ShipRecordInitSub *)((char *)resource + 0x95C));
        resource = (ShipRecordInitResource *)((char *)resource + 0x24);
    }

    self->field_9a4 = 0;
}
