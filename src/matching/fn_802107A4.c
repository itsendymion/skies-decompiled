typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptObjectPostTag0dObject {
    u32 field_00;
    u8 pad_04[4];
    u16 field_08;
    u8 pad_0A[2];
    u32 field_0C;
    u32 field_10;
    u8 pad_14[4];
    u16 identifier;
    u8 pad_1A[0x2A];
} ScriptObjectPostTag0dObject;

typedef struct ScriptObjectPostTag0dDestination {
    u8 pad_00[8];
    void *handle;
    ScriptObjectPostTag0dObject *object_0C;
    u8 pad_10[0x10];
    u32 type;
    u32 identifier;
    u32 taggedId;
    ScriptObjectPostTag0dObject *object_2C;
    ScriptObjectPostTag0dObject *object_30;
} ScriptObjectPostTag0dDestination;

typedef struct ScriptObjectPostTag0dGlobal {
    u8 pad_00[8];
    s16 nextId;
} ScriptObjectPostTag0dGlobal;

extern ScriptObjectPostTag0dGlobal field_script_state;
extern void *arena_allocate_counted_list0(u32 count, u32 size);
extern void *field_message_post(u32 type, u32 identifier, u32 taggedId,
                         ScriptObjectPostTag0dObject *object);

ScriptObjectPostTag0dObject *script_object_post_tag0d(ScriptObjectPostTag0dDestination *destination,
                              u32 identifier)
{
    u32 taggedId;
    ScriptObjectPostTag0dObject *object;

    object = arena_allocate_counted_list0(1, 0x44);

    if (object == 0) {
        return 0;
    }

    destination->object_30 = object;
    object->identifier = identifier;
    object->field_00 = 0;
    taggedId = (u16)field_script_state.nextId | 0x000D0000;
    object->field_08 = 0;
    object->field_0C = 0;
    object->field_10 = 0;

    destination->handle =
        field_message_post(6, identifier, taggedId, object);
    destination->type = 6;
    destination->identifier = (u16)identifier;
    destination->taggedId = taggedId;
    destination->object_2C = object;
    destination->object_0C = object;
    field_script_state.nextId++;
    return object;
}
