typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CardMenuStateCloseData {
    u8 field_00;
    u8 field_01;
    u8 pad_02[8];
    u8 field_0A;
} CardMenuStateCloseData;

typedef struct CardMenuStateCloseObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 pad_19[0x0B];
    CardMenuStateCloseData *data_24;
} CardMenuStateCloseObject;

typedef struct CardMenuStateCloseGlobal {
    u8 pad_00[0x84];
    u32 flags_84;
} CardMenuStateCloseGlobal;

extern u32 card_menu_result;
extern CardMenuStateCloseGlobal event_flag_bits;
/* These two declarations are the reverse of the definitions
   (`void save_menu_teardown(void)`, `void save_menu_release_shared_resources(void *object)`); harmless,
   since save_menu_release_shared_resources only forwards its argument to menu_resource_root_release, which does
   not use it. */
extern void save_menu_teardown(CardMenuStateCloseObject *object);
extern void save_menu_release_shared_resources(void);
extern void capture_release_texture(CardMenuStateCloseData *data);
extern void card_menu_free_location_file(CardMenuStateCloseObject *object);
extern void menu_restore_field_view(void);

void card_menu_state_close(CardMenuStateCloseObject *object)
{
    CardMenuStateCloseData *data;

    save_menu_teardown(object);
    save_menu_release_shared_resources();
    data = object->data_24;
    if (data->field_01 == 1) {
        if (data->field_00 == 0) {
            capture_release_texture(data);
        }
        data = object->data_24;
        if (data->field_0A == 1) {
            card_menu_result = data->field_0A;
            event_flag_bits.flags_84 =
                (event_flag_bits.flags_84 << 1) >> 1;
        } else {
            card_menu_result = 2;
        }
    } else {
        card_menu_free_location_file(object);
        card_menu_result = 1;
        menu_restore_field_view();
    }
    object->flags_18 |= 0x40;
}
