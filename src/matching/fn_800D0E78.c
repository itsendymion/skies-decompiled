typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ActorEntryTableUpdateElement {
    s16 field_00;
    s16 field_02;
    char pad_04[0x4];
    s16 field_08;
    s16 field_0A;
    u8 *field_0C;
    char pad_10[0x8];
    f32 field_18;
    f32 field_1C;
    char pad_20[0xC];
} ActorEntryTableUpdateElement;

typedef struct ActorEntryTableUpdateData {
    s16 field_00;
    s16 field_02;
    char pad_04[0x4];
    f32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    ActorEntryTableUpdateElement elements[1];
} ActorEntryTableUpdateData;

typedef struct ActorEntryTableUpdateObj {
    char pad_000[0x4C];
    s32 field_04C;
    char pad_050[0x10C];
    f32 field_15C;
    char pad_160[0x4];
    f32 field_164;
    char pad_168[0xF4];
    ActorEntryTableUpdateData *field_25C;
} ActorEntryTableUpdateObj;

extern f32 lbl_80349310;
extern f32 lbl_80349330;
extern const f32 lbl_80349350;
extern const f32 lbl_80349394;
extern const f32 lbl_80349398;
extern const f32 lbl_8034939C;
extern const f32 lbl_803493A0;

extern s32 angle_ease_toward(s32 target, s32 current, f32 step);
extern void field_ship_wind_sound(ActorEntryTableUpdateObj *obj, ActorEntryTableUpdateElement *element);
extern void hierarchy_level_set_rotation_y(u8 *arg0, s32 arg1, s32 arg2);
extern void hierarchy_level_set_rotation_x(u8 *arg0, s32 arg1, s32 arg2);

#pragma fp_contract on

void actor_entry_table_update(ActorEntryTableUpdateObj *obj) {
    ActorEntryTableUpdateData *data;
    ActorEntryTableUpdateElement *element;
    s32 count;
    s32 current;

    data = obj->field_25C;
    current = obj->field_04C;
    obj->field_04C = angle_ease_toward((s32)data->field_14, current, lbl_80349350);
    element = data->elements;
    count = data->field_02;

    do {
        switch (element->field_02) {
        case 0: {
            ActorEntryTableUpdateData *case_data = obj->field_25C;

            if (lbl_80349310 < obj->field_164) {
                element->field_1C = obj->field_164 / case_data->field_08 + lbl_80349330;
            } else {
                element->field_1C = lbl_80349330;
            }
            break;
        }
        case 1: {
            f32 value;
            f32 current;
            f32 difference;

            if (obj->field_25C->field_00 == 1) {
                value = obj->field_25C->field_0C / lbl_8034939C;
            } else {
                value = lbl_80349310;
            }
            current = element->field_18;
            difference = value - current;
            element->field_18 = difference * lbl_80349394 + current;
            hierarchy_level_set_rotation_y(element->field_0C, 1,
                        (s32)(lbl_803493A0 * element->field_18));
            break;
        }
        case 2: {
            f32 value;
            f32 current;
            f32 difference;

            if (obj->field_25C->field_00 == 1) {
                value = obj->field_25C->field_10;
            } else {
                value = lbl_80349310;
            }
            current = element->field_18;
            difference = value - current;
            element->field_18 = difference * lbl_80349394 + current;
            hierarchy_level_set_rotation_x(element->field_0C, 1,
                        (s32)(lbl_80349398 * element->field_18));
            break;
        }
        case 3:
            field_ship_wind_sound(obj, element);
            break;
        case 5:
            break;
        default:
            break;
        }
        element++;
    } while (--count > 0);
}
