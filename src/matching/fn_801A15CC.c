typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct CardMenuBuildChannelScreenRecord {
    u8 pad_00[0x04];
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    u8 pad_1c[0x26];
    u16 field_42;
    u8 pad_44[0x04];
    u16 field_48;
} CardMenuBuildChannelScreenRecord;

typedef struct CardMenuBuildChannelScreenResource {
    u8 pad_00[0x28];
    CardMenuBuildChannelScreenRecord *record_28;
} CardMenuBuildChannelScreenResource;

typedef struct CardMenuBuildChannelScreenInner {
    u8 mode;
    u8 type;
    u8 state;
    u8 previous_state;
    u8 command;
    u8 pad_05[0x207];
    CardMenuBuildChannelScreenResource *resource_20c;
    CardMenuBuildChannelScreenResource *resource_210;
    CardMenuBuildChannelScreenResource *resource_214;
    CardMenuBuildChannelScreenResource *resource_218;
    CardMenuBuildChannelScreenResource *resource_21c;
    u8 pad_220[0x3c];
    s32 resource_a;
    s32 resource_b;
} CardMenuBuildChannelScreenInner;

typedef struct CardMenuBuildChannelScreenObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1a[0x0a];
    CardMenuBuildChannelScreenInner *inner_24;
} CardMenuBuildChannelScreenObject;

typedef struct CardMenuBuildChannelScreenGlobal {
    u8 pad_00[0x14];
    u32 field_14;
    u8 pad_18[0x4c];
    u32 field_64;
} CardMenuBuildChannelScreenGlobal;

extern s32 screen_fading;
extern const f32 lbl_8034B654;
extern const f32 lbl_8034B66C;
extern const f32 lbl_8034B670;
extern CardMenuBuildChannelScreenGlobal card_channel_records;

extern CardMenuBuildChannelScreenResource *save_display_create_sibling_task(CardMenuBuildChannelScreenObject *owner);
extern CardMenuBuildChannelScreenResource *save_display_create_three_item_task(CardMenuBuildChannelScreenObject *owner, u16 selector);
extern CardMenuBuildChannelScreenResource *save_display_create_choice_box_task(CardMenuBuildChannelScreenObject *owner, u16 selector);
extern CardMenuBuildChannelScreenResource *save_display_create_task(CardMenuBuildChannelScreenObject *owner);
extern s32 memory_card_probe_status(s32 index);
extern void card_menu_set_help_text(CardMenuBuildChannelScreenObject *owner, int index);
extern void panel_record_start_two_axis(CardMenuBuildChannelScreenRecord *record, u16 duration, u16 field_48,
                        f32 field_0c, f32 field_10);
extern void panel_record_start_transition(CardMenuBuildChannelScreenRecord *record, u16 duration, s16 target_id,
                        f32 target);
extern void panel_record_set_animation_state(s16 *record, s16 field_23, s16 field_22);

void card_menu_build_channel_screen(CardMenuBuildChannelScreenObject *object) {
    int action;

    if (screen_fading == 0) {
        object->inner_24->resource_20c = save_display_create_sibling_task(object);
        panel_record_start_two_axis(object->inner_24->resource_20c->record_28, 6, 4,
                    lbl_8034B66C, lbl_8034B670);
        panel_record_set_animation_state((s16 *)object->inner_24->resource_20c->record_28, 15, 0);

        object->inner_24->resource_214 = save_display_create_three_item_task(object, object->inner_24->type == 1);
        panel_record_start_transition(object->inner_24->resource_214->record_28, 6, -1,
                    lbl_8034B654);
        panel_record_set_animation_state((s16 *)object->inner_24->resource_214->record_28, 15, 0);

        object->inner_24->resource_218 = save_display_create_choice_box_task(object, 0);
        panel_record_start_transition(object->inner_24->resource_218->record_28, 6, 4, lbl_8034B654);
        panel_record_set_animation_state((s16 *)object->inner_24->resource_218->record_28, 15, 2);

        object->inner_24->resource_21c = save_display_create_choice_box_task(object, 1);
        panel_record_start_transition(object->inner_24->resource_21c->record_28, 6, 4, lbl_8034B654);
        panel_record_set_animation_state((s16 *)object->inner_24->resource_21c->record_28, 15, 4);

        object->inner_24->resource_210 = save_display_create_task(object);

        if (card_channel_records.field_14 == 0 && card_channel_records.field_64 == 0) {
            object->inner_24->resource_a = memory_card_probe_status(0);
            object->inner_24->resource_b = memory_card_probe_status(1);
            object->inner_24->previous_state = object->inner_24->state;
            object->inner_24->state = 0;
            if (object->inner_24->resource_a != 1) {
                object->inner_24->state++;
            }
            if (object->inner_24->resource_b != 1) {
                object->inner_24->state++;
            }
        }

        action = object->inner_24->type == 0 ? 1 : 11;
        if (object->inner_24->resource_a == 0) {
            object->inner_24->command = 0;
        } else if (object->inner_24->resource_b == 0) {
            object->inner_24->command = 1;
        } else {
            object->inner_24->command = 2;
            action = 4;
        }
        card_menu_set_help_text(object, action);
        object->state_19 = 3;
    }
}
