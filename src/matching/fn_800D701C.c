typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct DoorActorAttachList {
    s32 count_00;
    s32 first_04;
    char pad_08[0x04];
    void *extra_0C;
} DoorActorAttachList;

typedef struct DoorActorAttachItem {
    char pad_00[0x04];
    u32 id_04;
    char pad_08[0x08];
    DoorActorAttachList *entries_10;
    char pad_14[0x08];
    DoorActorAttachList *options_1C;
} DoorActorAttachItem;

typedef struct DoorActorAttachHandle {
    char pad_00[0x1C];
    void *position_1C;
    char pad_20[0x04];
    void *rotation_24;
    void *extra_position_28;
    void *extra_rotation_2C;
} DoorActorAttachHandle;

typedef struct DoorActorAttachObject {
    char pad_00[0x38];
    u8 position_38[0x0C];
    u8 rotation_44[0x70];
    u8 extra_position_B4[0x0C];
    u8 extra_rotation_C0[0xAC];
    s16 mode_16C;
    char pad_16E[0x46];
    DoorActorAttachHandle *handle_1B4;
    char pad_1B8[0x10];
    DoorActorAttachItem *item_1C8;
    char pad_1CC[0x20];
    u8 flag_1EC;
    u8 flag_1ED;
    u8 flag_1EE;
    u8 flag_1EF;
    char pad_1F0[0x60];
    f32 timer_250;
    char pad_254[0x08];
    void *secondary_25C;
} DoorActorAttachObject;

extern s8 field_stage_path[0x100];
extern const f32 lbl_80349500;

extern DoorActorAttachHandle *collision_resource_find(s32 owner, u16 id);
extern s32 route_object_mode_setup(DoorActorAttachObject *object);
extern void pool_resource_set_matrices(DoorActorAttachHandle *handle);

s32 door_actor_attach(DoorActorAttachObject *object)
{
    DoorActorAttachItem *item = object->item_1C8;
    DoorActorAttachHandle *handle;
    DoorActorAttachList *options;
    u32 extra;
    s32 value;
    s32 id;
    s32 result = 1;

    if (item == 0) {
        return 1;
    }
    handle = collision_resource_find(0xFFFF, (u16)item->id_04);
    object->handle_1B4 = handle;
    object->flag_1ED = object->flag_1EC = extra = 0;
    if (handle != 0) {
        handle->position_1C = object->position_38;
        handle->rotation_24 = object->rotation_44;
        options = item->options_1C;
        if (options->count_00 > 2 && options->extra_0C != 0) {
            extra = (u32)options->extra_0C;
        }
        if (extra != 0) {
            handle->extra_position_28 = object->extra_position_B4;
            handle->extra_rotation_2C = object->extra_rotation_C0;
            object->mode_16C = 1;
            object->flag_1EE = 0;
            value = route_object_mode_setup(object);
            if ((s8)value < 0) {
                if (field_stage_path[0] == 0) {
                    object->timer_250 = lbl_80349500;
                    object->flag_1ED = 0;
                    object->flag_1EC = 1;
                    object->flag_1EF = 1;
                    result = 5;
                } else {
                    result = 2;
                }
            } else {
                result = value;
            }
        }
        pool_resource_set_matrices(handle);
    }
    if (item->entries_10->count_00 > 0) {
        id = item->entries_10->first_04;
        if (id >= 0) {
            object->secondary_25C = collision_resource_find(0xFFFF, (u16)id);
        } else {
            object->secondary_25C = 0;
        }
    }
    return result;
}
