typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct CardMenuStateProbeCardsInner {
    u8 mode;
    u8 type;
    u8 state;
    u8 previous_state;
    u8 pad_04[0x258];
    s32 resource_a;
    s32 resource_b;
} CardMenuStateProbeCardsInner;

typedef struct CardMenuStateProbeCardsObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    CardMenuStateProbeCardsInner *inner_24;
} CardMenuStateProbeCardsObject;

typedef struct CardMenuStateProbeCardsState {
    u8 pad_00[8];
    u32 flags_08;
} CardMenuStateProbeCardsState;

typedef struct CardMenuStateProbeCardsGlobal {
    u8 pad_00[0x14];
    u32 field_14;
    u8 pad_18[0x4C];
    u32 field_64;
} CardMenuStateProbeCardsGlobal;

extern CardMenuStateProbeCardsState *pad_record_table[];
extern CardMenuStateProbeCardsGlobal card_channel_records;

extern int card_menu_any_display_animating(CardMenuStateProbeCardsObject *object);
extern void card_menu_finish_animations(CardMenuStateProbeCardsObject *object);
extern s32 memory_card_probe_status(int index);
extern void card_menu_set_help_text(CardMenuStateProbeCardsObject *object, int value);

static inline int select_value(CardMenuStateProbeCardsInner *inner) {
    int value = 11;

    if (inner->type == 0) {
        value = 1;
    }
    return value;
}

void card_menu_state_probe_cards(CardMenuStateProbeCardsObject *object) {
    int value;

    if (card_menu_any_display_animating(object) == 0 || (pad_record_table[0]->flags_08 & 0x100) != 0) {
        card_menu_finish_animations(object);
        object->state_19 = 4;
    } else if ((pad_record_table[0]->flags_08 & 0x400) != 0) {
        object->state_19 = 30;
    }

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

    if (object->inner_24->state != 0) {
        value = select_value(object->inner_24);
    } else {
        value = 4;
    }
    card_menu_set_help_text(object, value);
}
