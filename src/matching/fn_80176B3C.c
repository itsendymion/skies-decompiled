typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

typedef struct SelectionScreenSetupSixEntryDisplayPayload {
    u8 pad_00[0x74];
    float field_74;
} SelectionScreenSetupSixEntryDisplayPayload;

typedef struct SelectionScreenSetupSixEntryDisplayNode {
    u8 pad_00[0x24];
    SelectionScreenSetupSixEntryDisplayPayload *payload_24;
} SelectionScreenSetupSixEntryDisplayNode;

typedef struct SelectionScreenSetupSixEntryDisplayState {
    u8 pad_00[0x14];
    int field_14;
    u8 pad_18[4];
    u32 field_1C;
    u8 pad_20[0x24];
    u32 field_44;
    u8 pad_48[4];
    int field_4C;
} SelectionScreenSetupSixEntryDisplayState;

typedef struct SelectionScreenSetupSixEntryDisplayEntry {
    int field_00;
    int field_04;
    u8 field_08;
    u8 pad_09;
    s8 field_0A;
    u8 pad_0B[0x85];
} SelectionScreenSetupSixEntryDisplayEntry;

typedef struct SelectionScreenSetupSixEntryDisplayRecord {
    u8 pad_00[0x0F];
    s8 field_0F;
} SelectionScreenSetupSixEntryDisplayRecord;

static inline SelectionScreenSetupSixEntryDisplayPayload *Fn80176B3CPayloadAt(SelectionScreenSetupSixEntryDisplayNode *node)
{
    return node->payload_24;
}

extern SelectionScreenSetupSixEntryDisplayNode *menu_screen_table[];
extern u8 menu_page_records[];
extern u8 game_progress[];
extern u8 *field_menu_root;
extern u32 equipment_changes_shown;

extern const float lbl_8034AF14;
extern const float lbl_8034AF18;

extern int moon_stones_owned_mask_byte(void *payload);
extern void inventory_query_run(SelectionScreenSetupSixEntryDisplayEntry *entry, s8 arg1, int arg2,
                        int arg3, int mode);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);
extern void field_menu_set_help_text(void *value);

void selection_screen_setup_six_entry_display(void)
{
    u8 *config;
    SelectionScreenSetupSixEntryDisplayState *state;
    SelectionScreenSetupSixEntryDisplayNode **table;
    u32 index;
    u32 bit;
    u32 mask;
    u32 flags;
    SelectionScreenSetupSixEntryDisplayNode *node;
    SelectionScreenSetupSixEntryDisplayPayload *payload;
    SelectionScreenSetupSixEntryDisplayEntry entry;

    config = menu_page_records;
    state = *(SelectionScreenSetupSixEntryDisplayState **)(*(u8 **)(field_menu_root + 0x24));
    table = &menu_screen_table[4];

    payload = Fn80176B3CPayloadAt(table[0x42]);
    payload->field_74 = lbl_8034AF14;
    payload = Fn80176B3CPayloadAt(table[0x43]);
    payload->field_74 = lbl_8034AF14;
    payload = Fn80176B3CPayloadAt(table[0x44]);
    payload->field_74 = lbl_8034AF14;
    payload = Fn80176B3CPayloadAt(table[0x45]);
    payload->field_74 = lbl_8034AF14;
    payload = Fn80176B3CPayloadAt(table[0x46]);
    payload->field_74 = lbl_8034AF14;
    payload = Fn80176B3CPayloadAt(table[0x47]);
    payload->field_74 = lbl_8034AF14;

    *(u32 *)((u8 *)state + 0x04) = 0;

    index = *(u32 *)(config + 0x3C4) + 0x43;
    node = table[index];
    payload = Fn80176B3CPayloadAt(node);
    payload->field_74 += lbl_8034AF18;
    node = table[index];
    payload = Fn80176B3CPayloadAt(node);
    payload->field_74 += lbl_8034AF18;

    state->field_1C = moon_stones_owned_mask_byte(payload);
    mask = 1;
    flags = state->field_1C;

    for (bit = 0; bit < 6; bit++) {
        switch ((flags & (mask << bit)) != 0) {
        case 1:
            goto flags_done;
        default:
            break;
        }
    }

flags_done:
    state->field_14 =
        ((SelectionScreenSetupSixEntryDisplayRecord *)
             (game_progress +
              ((s8)game_progress[*(u32 *)(config + 0x7C) + 0x328] *
               0x5C)))
            ->field_0F;
    state->field_44 = 0;

    inventory_query_run(&entry,
                (s8)game_progress[*(u32 *)(config + 0x7C) + 0x328],
                *(u32 *)(config + 0x3C4) + 1,
                state->field_44,
                3);

    state->field_4C = entry.field_0A;
    menu_record_set_five_flags((u32 *)state, 1, 0, 0, 0, 1);
    equipment_changes_shown = 0;
    field_menu_set_help_text(0);
}
