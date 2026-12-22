typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct ActorEntryTableDrawElementResource {
    char pad_00[0x4];
    u32 count;
} ActorEntryTableDrawElementResource;

typedef struct ActorEntryTableDrawElement {
    s16 active;
    s16 type;
    f32 value_04;
    u32 value_08;
    u32 value_0C;
    ActorEntryTableDrawElementResource *resource_10;
    u32 value_14;
    f32 value_18;
    f32 value_1C;
    u32 value_20;
    u32 value_24;
    char pad_28[0x4];
} ActorEntryTableDrawElement;

typedef struct ActorEntryTableDrawData {
    s16 mode;
    s16 count;
    char pad_04[0x14];
    ActorEntryTableDrawElement elements[1];
} ActorEntryTableDrawData;

typedef struct ActorEntryTableDrawObject {
    char pad_000[0x1C];
    f32 field_01C;
    char pad_020[0x24];
    u32 field_044;
    char pad_048[0x4];
    u32 field_04C;
    char pad_050[0x94];
    u32 field_0E4;
    u32 field_0E8;
    u32 field_0EC;
    char pad_0F0[0x10];
    u32 field_100;
    char pad_104[0x72];
    unsigned short field_176;
    char pad_178[0x14];
    f32 field_18C;
    f32 field_190;
    char pad_194[0x18];
    u32 field_1AC;
    u32 field_1B0;
    char pad_1B4[0xA8];
    ActorEntryTableDrawData *data;
} ActorEntryTableDrawObject;

__declspec(section ".sdata") extern u32 route_fog_draw_unlit;
__declspec(section ".sdata2") extern const f64 lbl_80349380;
extern void route_object_draw_with_textures(ActorEntryTableDrawObject *object);
extern void route_object_draw_plain_wrapped(ActorEntryTableDrawObject *object);
extern void route_object_draw_scroll_slot(ActorEntryTableDrawObject *object);
extern void route_object_draw_deferred_fog(ActorEntryTableDrawObject *object);

void actor_entry_table_draw(ActorEntryTableDrawObject *object) {
    ActorEntryTableDrawData *data;
    ActorEntryTableDrawElement *element;
    s32 count;

    data = object->data;
    count = data->count;
    element = data->elements;

    do {
        if (element->active != 0) {
            switch (element->type) {
        case 0:
            object->field_100 = element->value_08;
            object->field_0E4 = element->value_0C;
            object->field_0E8 = (u32)element->resource_10;
            object->field_0EC = element->value_14;
            object->field_18C = element->value_18;
            object->field_190 = element->value_1C;
            route_object_draw_with_textures(object);
            element->value_18 = object->field_18C;

            if (element->resource_10 != 0) {
                u32 frames = element->resource_10->count - 1;
                f32 step = (f32)frames;

                if (element->value_18 > step) {
                    element->value_18 -= step;
                }
            }
            break;

        case 1:
        case 2:
        case 5:
            object->field_100 = element->value_08;
            object->field_0E4 = element->value_0C;
            route_object_draw_plain_wrapped(object);
            break;

        case 3: {
            f32 saved = object->field_01C;

            object->field_01C = element->value_04;
            object->field_1AC = element->value_20;
            object->field_1B0 = element->value_24;
            object->field_176 |= 0x4000;
            route_object_draw_scroll_slot(object);
            {
                u32 flags = object->field_176;
                flags &= ~0x4000;
                object->field_176 = (unsigned short)flags;
            }
            object->field_01C = saved;
            break;
        }

        case 4: {
            u32 saved_04C;
            u32 saved_044;

            saved_044 = object->field_044;
            saved_04C = object->field_04C;

            object->field_04C = 0;
            object->field_044 = 0;
            {
                u32 saved_global = route_fog_draw_unlit;

            route_fog_draw_unlit = 1;
            object->field_100 = 0;
            object->field_0E4 = element->value_0C;
            route_object_draw_deferred_fog(object);
            route_fog_draw_unlit = saved_global;
            }
            object->field_044 = saved_044;
            object->field_04C = saved_04C;
            break;
        }

            default:
                break;
            }
        }

        element++;
    } while (--count > 0);
}
