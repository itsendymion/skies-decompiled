typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct RouteObjectModeSetupSub {
    s32 state_00;
    char pad_04[0x18];
    s32 level_1C;
} RouteObjectModeSetupSub;

typedef struct RouteObjectModeSetupRecord {
    char pad_00[0x08];
    u32 flags_08;
    RouteObjectModeSetupSub *sub_0C;
} RouteObjectModeSetupRecord;

typedef struct RouteObjectModeSetupItem {
    char pad_00[0x04];
    u32 id_04;
} RouteObjectModeSetupItem;

typedef struct RouteObjectModeSetupObject {
    char pad_00[0x188];
    u32 flags_188;
    char pad_18C[0x3C];
    RouteObjectModeSetupItem *item_1C8;
    char pad_1CC[0x20];
    u8 flag_1EC;
    u8 flag_1ED;
    s8 level_1EE;
    s8 flag_1EF;
} RouteObjectModeSetupObject;

extern RouteObjectModeSetupRecord *field_record_find_lowest(s32 kind, u32 id);
extern void door_motion_start(RouteObjectModeSetupObject *object);
extern void door_actor_motion_start(RouteObjectModeSetupObject *object);

s32 route_object_mode_setup(RouteObjectModeSetupObject *object)
{
    s8 level;
    s32 result = -1;
    RouteObjectModeSetupRecord *record;
    RouteObjectModeSetupSub *sub;
    s8 mode;
    s32 value;

    record = field_record_find_lowest(8, object->item_1C8->id_04);
    if (record != 0) {
        sub = record->sub_0C;
        if (sub != 0) {
            level = sub->level_1C == 0 ? object->level_1EE : sub->level_1C - 1;
            sub->state_00 = 2;
        }
        switch (record->flags_08 >> 16) {
        case 0:
            mode = level == 0 ? 6 : 8;
            object->flag_1ED = 0;
            object->flag_1EC = 1;
            if (mode == 6) {
                object->flag_1EF = 1;
                value = 5;
            } else {
                value = 7;
                object->flag_1EF = 0;
            }
            result = value;
            break;
        case 1:
            mode = level == 0 ? 6 : 8;
            object->flag_1ED = 1;
            object->flag_1EC = 1;
            if (mode == 6) {
                object->flag_1EF = 1;
                value = 5;
            } else {
                value = 7;
                object->flag_1EF = 0;
            }
            result = value;
            object->flag_1ED = 0;
            object->flag_1EC = 0;
            break;
        case 2:
            mode = level == 0 ? 6 : 8;
            object->flag_1ED = 1;
            object->flag_1EC = 1;
            if (mode == 6) {
                object->flag_1EF = 1;
                value = 5;
            } else {
                value = 7;
                object->flag_1EF = 0;
            }
            result = value;
            break;
        case 3:
            object->flag_1ED = 0;
            object->flag_1EC = 0;
            value = level;
            if (value == 0) {
                door_motion_start(object);
            } else {
                door_actor_motion_start(object);
            }
            object->level_1EE = value;
            result = 2;
            object->flag_1EF = value;
            break;
        case 4:
            object->flags_188 |= 1;
            break;
        case 5:
            object->flags_188 &= 0xFFFFFFFE;
            break;
        }
    }
    return result;
}
