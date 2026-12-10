typedef signed int s32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Fn80147EACEntryObjectData {
    char pad_000[0x17A];
    u16 id;
} Fn80147EACEntryObjectData;

typedef struct Fn80147EACEntryObject {
    char pad_000[0x24];
    Fn80147EACEntryObjectData *data;
} Fn80147EACEntryObject;

typedef struct Fn80147EACEntry {
    Fn80147EACEntryObject *object;
    char pad_004[0xC];
    s32 slot;
} Fn80147EACEntry;

typedef struct Fn80147EACFound {
    char pad_000[0x8];
    s32 field_8;
} Fn80147EACFound;

typedef struct Fn80147EACGlobal {
    char pad_0000[0x15D8];
    s32 field_15D8;
    s32 field_15DC;
    s32 field_15E0;
    s32 field_15E4;
    s32 field_15E8;
    s32 field_15EC;
    s32 field_15F0;
    s32 field_15F4;
    s32 field_15F8;
    s32 field_15FC;
    s32 field_1600;
    s32 field_1604;
    s32 field_1608;
    s32 field_160C;
    s32 field_1610;
} Fn80147EACGlobal;

extern Fn80147EACEntry ship_crew_entries[];
extern Fn80147EACGlobal field_script_state;
extern s32 ship_crew_entry_count;
extern char ship_view_figures_message[];

extern u8 *ship_side_records(void);
extern u8 *ship_party_record(void);
extern Fn80147EACFound *ship_crew_entry_find(s32 arg0);
extern s32 ship_card_kind_result_code(s32 arg0, s32 arg1);
extern void debug_print_compiled_out(char *format, ...);

void ship_view_figures(s32 arg0) {
    s32 slot;
    u8 *selected;
    Fn80147EACEntry *entry;
    Fn80147EACFound *found;

    if (arg0 == 0 || arg0 == 0xFFFF) {
        u8 *base;
        s32 initial_value;

        base = ship_party_record();
        initial_value = (s16)*(s16 *)(base + 0x8);
        selected = base + 0x238;
        field_script_state.field_160C = initial_value;
        field_script_state.field_1610 = ship_card_kind_result_code(0, arg0);
    } else {
        slot = -1;
        {
            s32 i;

            for (i = 0; i < ship_crew_entry_count; i++) {
                entry = &ship_crew_entries[i];
                if (arg0 == entry->object->data->id) {
                    slot = entry->slot;
                }
            }
        }

        if (slot == -1) {
            debug_print_compiled_out(ship_view_figures_message, arg0);
        }

        selected = ship_side_records() + slot * 0x10C;
        field_script_state.field_160C = 0;
        field_script_state.field_1610 = ship_card_kind_result_code(1, arg0);
    }

    found = ship_crew_entry_find(arg0);
    field_script_state.field_15D8 = found->field_8;
    field_script_state.field_15DC = *(s32 *)(selected + 0x14);
    field_script_state.field_15E0 = *(s16 *)(selected + 0x76);
    field_script_state.field_15E4 = *(s16 *)(selected + 0x98);
    field_script_state.field_15E8 = *(s16 *)(selected + 0xBA);
    field_script_state.field_15EC = *(s16 *)(selected + 0xDC);
    field_script_state.field_15F0 = *(s16 *)(selected + 0x7A);
    field_script_state.field_15F4 = *(s16 *)(selected + 0x9C);
    field_script_state.field_15F8 = *(s16 *)(selected + 0xBE);
    field_script_state.field_15FC = *(s16 *)(selected + 0xE0);
    field_script_state.field_1600 = *(s16 *)(selected + 0x1C);
    field_script_state.field_1604 = *(s16 *)(selected + 0x20);
    field_script_state.field_1608 = *(s16 *)(selected + 0x24);
}
