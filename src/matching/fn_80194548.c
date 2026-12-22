typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct FieldMenuFormatListSelectionRecord {
    s32 field_00;
    s32 field_04;
    u8 pad_08[0x3c];
    s32 field_44;
} FieldMenuFormatListSelectionRecord;

typedef struct FieldMenuFormatListSelectionOwner {
    u8 pad_00[0x24];
    FieldMenuFormatListSelectionRecord **slot_24;
} FieldMenuFormatListSelectionOwner;

typedef struct FieldMenuFormatListSelectionGridEntry {
    s32 field_00[9];
    s32 key_24;
} FieldMenuFormatListSelectionGridEntry;

typedef struct FieldMenuFormatListSelectionGridIterator {
    s32 index;
    FieldMenuFormatListSelectionGridEntry *entry;
} FieldMenuFormatListSelectionGridIterator;

extern u8 menu_page_records[];
extern FieldMenuFormatListSelectionOwner *field_menu_root;
extern char field_menu_format_list_selection_format1[];
extern char field_menu_format_list_selection_format2[];
extern FieldMenuFormatListSelectionGridEntry discovery_entries[];
extern s32 fn_8025CB24(void *dst, char *format, ...);

s32 field_menu_format_list_selection(void *dst, s32 arg1, s32 fallback) {
    FieldMenuFormatListSelectionRecord *child = field_menu_root->slot_24[0];
    s32 state = *(s32 *)(menu_page_records + 0x70c);
    s32 selected_result = fallback;

    if (state == 1) {
        goto state_1;
    }
    if (state >= 1) {
        goto done;
    }
    if (state < 0) {
        selected_result = fallback;
    } else {
        selected_result = (s8)fn_8025CB24(
            dst, field_menu_format_list_selection_format1,
            child->field_04 + child->field_44 * 6);
    }
    goto done;

state_1:
    {
        FieldMenuFormatListSelectionGridIterator iterator;
        s32 value = child->field_04 + child->field_44 * 8;

        iterator.index = 0;
        iterator.entry = discovery_entries;
        for (; iterator.index < 0x58;
             iterator.entry++, iterator.index++) {
            if (value == iterator.entry->key_24) {
                selected_result = iterator.index;
                goto format_state_1;
            }
        }

        if (iterator.index == 0x58) {
            selected_result = 0;
        }

format_state_1:
        selected_result = (s8)fn_8025CB24(
            dst, field_menu_format_list_selection_format2, selected_result);
        goto done;
    }

done:
    return selected_result;
}
