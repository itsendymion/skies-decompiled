typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct DoorTurnBeginOpenRecord {
    char pad_00[0x28];
    u32 duration_28;
    s32 offset_2C;
} DoorTurnBeginOpenRecord;

typedef struct DoorTurnBeginOpenItem {
    char pad_00[0x10];
    DoorTurnBeginOpenRecord *record_10;
} DoorTurnBeginOpenItem;

typedef struct DoorTurnBeginOpenObject {
    char pad_00[0x164];
    f32 rate_164;
    char pad_168[0x60];
    DoorTurnBeginOpenItem *item_1C8;
    char pad_1CC[0x88];
    f32 target_254;
} DoorTurnBeginOpenObject;

extern const f32 lbl_80349698;
extern const f32 lbl_803496BC;

extern s32 route_parameter_count_at_least(DoorTurnBeginOpenObject *object, s32 kind);

void door_turn_begin_open(DoorTurnBeginOpenObject *object)
{
    f32 target;

    if (object != 0 && route_parameter_count_at_least(object, 0xB) != 0 && &object->rate_164 != 0 && &object->target_254 != 0) {
        object->rate_164 = (f32)object->item_1C8->record_10->duration_28 / lbl_803496BC;
        target = lbl_80349698;
        if (route_parameter_count_at_least(object, 0xB) != 0) {
            target = (f32)object->item_1C8->record_10->offset_2C;
        }
        object->target_254 = target;
        if (object->target_254 < lbl_80349698) {
            object->rate_164 = -object->rate_164;
        }
    }
}
