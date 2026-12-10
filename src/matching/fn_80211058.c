typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80211058Object {
    u8 pad_00[8];
    u16 field_08;
    u8 pad_0A[2];
    u32 field_0C;
    u32 field_10;
} Fn80211058Object;

typedef struct Fn80211058Destination {
    u8 pad_00[8];
    void *handle;
    Fn80211058Object *object_0C;
    u8 pad_10[0x10];
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn80211058Object *object_2C;
} Fn80211058Destination;

typedef struct Fn80211058Global {
    u8 pad_00[8];
    s16 nextId;
} Fn80211058Global;

extern Fn80211058Global field_script_state;
extern void *field_message_post(u32 type, u32 identifier, u32 taggedId,
                         Fn80211058Object *object);

void script_command_post_object(Fn80211058Destination *destination, u32 type,
                 u32 identifier, u32 tag, u32 instance,
                 Fn80211058Object *object)
{
    instance = (tag << 16) | (u16)instance;
    object->field_08 = 0;
    object->field_0C = 0;
    object->field_10 = 0;
    destination->handle =
        field_message_post(type, identifier, instance, object);
    destination->type = type;
    destination->identifier = (u16)identifier;
    destination->taggedId = instance;
    destination->object_2C = object;
    destination->object_0C = object;
    field_script_state.nextId++;
}
