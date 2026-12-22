typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;

typedef struct SaveDisplayDrawSlotStatusPayload24 {
    u8 mode;
} SaveDisplayDrawSlotStatusPayload24;

typedef struct SaveDisplayDrawSlotStatusPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    u8 pad_0c[0x28];
    f32 field_34;
} SaveDisplayDrawSlotStatusPayload28;

typedef struct SaveDisplayDrawSlotStatusParentPayload {
    u8 pad_00[0x18];
    f32 scale;
} SaveDisplayDrawSlotStatusParentPayload;
typedef struct SaveDisplayDrawSlotStatusParent {
    u8 pad_00[0x24];
    SaveDisplayDrawSlotStatusParentPayload *payload_24;
} SaveDisplayDrawSlotStatusParent;

typedef struct SaveDisplayDrawSlotStatusObject {
    u8 pad_00[0x08];
    SaveDisplayDrawSlotStatusParent *parent;
    u8 pad_0c[0x18];
    SaveDisplayDrawSlotStatusPayload24 *payload_24;
    SaveDisplayDrawSlotStatusPayload28 *payload_28;
} SaveDisplayDrawSlotStatusObject;

typedef struct SaveDisplayDrawSlotStatusEntry {
    u8 pad_00[0x04];
    u16 resource_mode;
    u16 icon_index;
    u32 elapsed;
    s16 value;
    s8 markers[4];
} SaveDisplayDrawSlotStatusEntry;

typedef struct Event {
    void *list;
    f32 z;
    f32 rgb;
    f32 alpha;
    void *resource;
    u32 color;
    u16 flags;
} Event;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B6B8;
extern const f32 lbl_8034B6D8;
extern const f32 lbl_8034B6FC;
extern const f32 lbl_8034B70C;
extern const f32 lbl_8034B724;
extern const f32 lbl_8034B728;
extern const f32 lbl_8034B72C;
extern const f32 lbl_8034B730;
extern const f32 lbl_8034B734;
extern const f32 lbl_8034B738;
extern const f32 lbl_8034B73C;
extern const f32 lbl_8034B740;
extern const f32 lbl_8034B744;
extern const f32 lbl_8034B748;
extern const f32 lbl_8034B74C;
extern const f32 lbl_8034B750;
extern const f32 lbl_8034B754;
extern const f32 lbl_8034B758;
extern const f32 lbl_8034B75C;
extern const f32 lbl_8034B760;

extern u16 save_slot_status_sprites[];
extern void *save_place_names[];
extern u8 menu_resource_root[];

extern void menu_draw_number_sprites_at(void *resource, s32 group, s32 value,
                        f32 x, f32 y, f32 z, f32 scale);
extern void menu_sprites_draw_models_at(void *resource, void *group, s32 count,
                        f32 x, f32 y, f32 z, f32 scale, f32 color);
extern void menu_sprites_draw_list_at(Event *event, const f32 *position);
extern void *sprite_file_find_group(void *table, u32 index);
extern void text_queue_at_position(s32 x, s32 y, void *text);

void save_display_draw_slot_status(SaveDisplayDrawSlotStatusObject *object, SaveDisplayDrawSlotStatusEntry *status) {
    SaveDisplayDrawSlotStatusPayload28 *payload;
    Event event;
    f32 position[2];
    s32 i;

    text_queue_at_position(
        (s32)(lbl_8034B724 + object->payload_28->field_04),
        (s32)(lbl_8034B728 + object->payload_28->field_08),
        save_place_names[status->icon_index]);

    payload = object->payload_28;

    menu_sprites_draw_models_at(
        sprite_file_find_group(*(void **)(menu_resource_root + 0x20),
                    (status->resource_mode & 1) + 0x1e),
        *(void **)(menu_resource_root + 8),
        1,
        lbl_8034B72C + payload->field_04,
        lbl_8034B730 + payload->field_08,
        lbl_8034B734 + payload->field_00,
        payload->field_34 * object->parent->payload_24->scale,
        lbl_8034B6B4);

    payload = object->payload_28;
    menu_draw_number_sprites_at(
        (void *)2,
        2,
        status->value,
        lbl_8034B70C + (lbl_8034B728 + payload->field_04),
        lbl_8034B738 + payload->field_08,
        lbl_8034B73C + payload->field_00,
        payload->field_34 * object->parent->payload_24->scale);

    {
        u32 hours;
        u32 minutes;

        /* 0x225432B = 9999 * 3600 + 59: the display saturates at 9999:59 */
        if (status->elapsed >= 0x225432b) {
            hours = 9999;
            minutes = 59;
        } else {
            minutes = status->elapsed / 60;
            hours = minutes / 60;
            minutes = minutes - hours * 60;
        }

        payload = object->payload_28;
        menu_draw_number_sprites_at(
            (void *)2,
            5,
            hours,
            lbl_8034B740 + (lbl_8034B744 + payload->field_04),
            lbl_8034B738 + payload->field_08,
            lbl_8034B748 + payload->field_00,
            payload->field_34 * object->parent->payload_24->scale);

        payload = object->payload_28;
        menu_draw_number_sprites_at(
            (void *)0x8002,
            2,
            minutes,
            lbl_8034B74C + (lbl_8034B750 + payload->field_04),
            lbl_8034B738 + payload->field_08,
            lbl_8034B754 + payload->field_00,
            payload->field_34 * object->parent->payload_24->scale);
    }

    payload = object->payload_28;
    position[1] = lbl_8034B758 + payload->field_08;
    position[0] = lbl_8034B75C + payload->field_04;
    event.rgb = payload->field_34 * object->parent->payload_24->scale;
    event.alpha = lbl_8034B6B4;
    event.z = lbl_8034B6FC + payload->field_00;
    {
        u8 *context = menu_resource_root;
        event.resource = *(void **)(context + 0xc);
        event.flags = 5;
        event.color = -1;
        for (i = 0; i < 4; i++) {
            s8 marker = status->markers[i];
            if (marker != -1) {
                event.list = sprite_file_find_group(
                    *(void **)(context + 0x14),
                    save_slot_status_sprites[marker]);
                menu_sprites_draw_list_at(&event, position);

                event.z -= lbl_8034B6D8;
                event.list = sprite_file_find_group(
                    *(void **)(context + 0x14), 5);
                menu_sprites_draw_list_at(&event, position);

                event.z -= lbl_8034B6B8;
                position[0] += lbl_8034B760;
            }
        }
    }
}
