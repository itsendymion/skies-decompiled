typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8014FCF0Sub {
    char pad[0x24];
} Fn8014FCF0Sub;

typedef struct Fn8014FCF0Data {
    char pad_00[0x1E4];
    void *field_1e4;
} Fn8014FCF0Data;

typedef struct Fn8014FCF0Resource {
    char pad_00[0x24];
    Fn8014FCF0Data *data;
} Fn8014FCF0Resource;

typedef struct Fn8014FCF0Self {
    Fn8014FCF0Resource *resource;
    Fn8014FCF0Data *data;
    void *field_08;
    u16 field_0c;
    u16 field_0e;
    char pad_10[0x94C];
    Fn8014FCF0Sub sub[2];
    u32 field_9a4;
} Fn8014FCF0Self;

extern void *memset(void *dest, int value, unsigned long count);
extern Fn8014FCF0Resource *field_index_spawned_object(u32 id);
extern u16 ship_resource_name_prefix_class(Fn8014FCF0Data *data);
extern void ship_attachment_init(Fn8014FCF0Sub *sub);

/* Initialises a 0xA00-byte ship-battle record for resource id `id`: resolved
 * resource/data, name-prefix class (+0x0C), owner index (+0x0E) and the two
 * 0x24-byte attachment sub-states at +0x95C/+0x980. */
void ship_record_init(Fn8014FCF0Self *self, u32 id, int value) {
    Fn8014FCF0Resource *resource;
    Fn8014FCF0Data *data;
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
    resource = (Fn8014FCF0Resource *)self;
    for (i = 0; i < 2; i++) {
        ship_attachment_init((Fn8014FCF0Sub *)((char *)resource + 0x95C));
        resource = (Fn8014FCF0Resource *)((char *)resource + 0x24);
    }

    self->field_9a4 = 0;
}
