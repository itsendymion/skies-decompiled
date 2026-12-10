typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn802110E8Object Fn802110E8Object;

typedef struct Fn802110E8Destination {
    u8 pad_00[8];
    void *handle;
    Fn802110E8Object *object_0C;
    u8 pad_10[0x10];
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn802110E8Object *object_2C;
} Fn802110E8Destination;

typedef struct Fn802110E8Global {
    u8 pad_00[8];
    s16 nextId;
} Fn802110E8Global;

extern Fn802110E8Global field_script_state;
extern void *field_message_post(u32 type, u32 identifier, u32 taggedId,
                         Fn802110E8Object *object);

void script_command_post_object_unlinked(Fn802110E8Destination *destination, u32 type,
                 u32 identifier, u32 tag, u32 instance,
                 Fn802110E8Object *object)
{
    destination->object_0C = 0;
    instance = (tag << 16) | (u16)instance;
    destination->handle =
        field_message_post(type, identifier, instance, object);
    destination->type = type;
    destination->identifier = (u16)identifier;
    destination->taggedId = instance;
    destination->object_2C = object;
    field_script_state.nextId++;
}
