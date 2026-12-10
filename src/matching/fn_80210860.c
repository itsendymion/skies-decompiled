typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80210860Object {
    u32 field_00;
    u8 pad_04[4];
    u16 field_08;
    u8 pad_0A[2];
    u32 field_0C;
    u32 field_10;
    u8 pad_14[4];
    u16 identifier;
    u8 pad_1A[2];
    u32 slot;
    u8 pad_20[0x24];
} Fn80210860Object;

typedef struct Fn80210860Destination {
    u8 pad_00[8];
    void *handle;
    Fn80210860Object *object_0C;
    u8 pad_10[0x10];
    u32 type;
    u32 identifier;
    u32 taggedId;
    Fn80210860Object *object_2C;
    Fn80210860Object *object_30;
} Fn80210860Destination;

typedef struct Fn80210860Global {
    u8 pad_00[8];
    s16 nextId;
} Fn80210860Global;

extern Fn80210860Global field_script_state;
extern char lbl_802D6670[];
extern char lbl_802D6694[];
extern Fn80210860Object *arena_allocate_counted_list0(u32 count, u32 size);
extern s16 script_slot_reserve(u32 identifier);
extern s16 script_slot_find_by_id(u32 identifier);
extern void debug_print_compiled_out(char *format, ...);
extern void *field_message_post(u32 type, u32 identifier, u32 taggedId,
                         Fn80210860Object *object);

Fn80210860Object *script_slot_object_post(Fn80210860Destination *destination,
                              u32 identifier)
{
    Fn80210860Object *object;
    u32 taggedId;
    s32 slot;

    object = arena_allocate_counted_list0(1, 0x44);
    if (object != 0) {
        destination->object_30 = object;
        object->identifier = identifier;
        object->field_00 = 0;
        slot = script_slot_reserve(identifier);
        if (slot != -1) {
            if (slot > 0x100) {
                debug_print_compiled_out(lbl_802D6670, identifier);
            }
            object->slot = (u16)slot;
            taggedId = (u16)field_script_state.nextId | 0x00020000;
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
        } else {
            slot = script_slot_find_by_id(identifier);
            if (slot != -1) {
                object->slot = (u16)slot;
                taggedId = (u16)field_script_state.nextId | 0x00020000;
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
            } else {
                debug_print_compiled_out(lbl_802D6694);
            }
        }
    }
    return object;
}
