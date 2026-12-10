typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn800D1324Backref Fn800D1324Backref;
typedef struct Fn800D1324TypeList Fn800D1324TypeList;
typedef struct Fn800D1324ValueList Fn800D1324ValueList;

typedef struct Fn800D1324Owner {
    u8 pad_000[0x1C8];
    Fn800D1324Backref *backref_1C8;
    u8 pad_1CC[0x4C];
    s32 count_218;
    u8 pad_21C[0x40];
    void *entries_25C;
} Fn800D1324Owner;

struct Fn800D1324Backref {
    u8 pad_00[0x10];
    Fn800D1324TypeList *types_10;
    void *list_14;
    u8 pad_18[0x4];
    Fn800D1324ValueList *values_1C;
};

struct Fn800D1324TypeList {
    s32 count_00;
    u8 pad_04[0x20];
    s32 types_24[1];
};

struct Fn800D1324ValueList {
    s32 count_00;
    s32 values_04[1];
};

typedef struct Fn800D1324Entry {
    s16 state_00;
    s16 type_02;
    float field_04;
    void *handle_08;
    void *resource_0C;
    s32 value_10;
    s32 value_14;
    float field_18;
    float field_1C;
    void *field_20;
    void *field_24;
    u8 pad_28[0x4];
} Fn800D1324Entry;

typedef struct Fn800D1324Header {
    s16 field_00;
    s16 count_02;
    s32 mode_04;
    float field_08;
    float field_0C;
    float field_10;
    float field_14;
    Fn800D1324Entry entries_18[1];
} Fn800D1324Header;

typedef struct Fn800D1324Point {
    s16 x;
    s16 y;
} Fn800D1324Point;

extern s8 script_byte_variables[];
extern u8 bridge_ship_records[];
extern u32 event_flag_bits[];
extern const float lbl_80349310;
extern const float lbl_80349338;
extern char lbl_802B1538[];
extern char uv_manager;

extern void *arena_allocate_tracked(s32 size);
extern void *field_record_model_textures(void **out, Fn800D1324Backref *backref, s32 index);
extern void texture_cache_register_list(void *model);
extern void hierarchy_level_mask_flags(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void *texture_slot_acquire(void *manager, void *key, void *resource, void *other, Fn800D1324Point *point);
extern void *texture_slot_allocate_placeholder(void);
extern void debug_print_compiled_out(char *format, ...);

void actor_entry_table_build(Fn800D1324Owner *owner) {
    s32 count;
    s32 i;
    s32 type_count;
    s32 value_count;
    s32 value_index;
    Fn800D1324Backref *backref;
    Fn800D1324Header *header;
    Fn800D1324Entry *entry;
    Fn800D1324TypeList *types;
    Fn800D1324ValueList *values;
    s32 *type_cursor;
    s32 *value_cursor;

    owner->entries_25C = 0;
    backref = owner->backref_1C8;
    count = *(s32 *)backref->list_14;

    if (count > 0) {
        header = arena_allocate_tracked(((count - 1) * sizeof(Fn800D1324Entry)) + sizeof(Fn800D1324Header));
        if (header != 0) {
            header->field_00 = 0;
            header->count_02 = count;
            header->mode_04 = script_byte_variables[6];
            header->field_08 = *(float *)(bridge_ship_records + (header->mode_04 << 5));
            header->field_14 = lbl_80349310;
            header->field_10 = lbl_80349310;
            header->field_0C = lbl_80349310;

            types = backref->types_10;
            values = backref->values_1C;
            type_count = types->count_00;
            type_cursor = types->types_24;
            value_count = values->count_00;
            value_cursor = values->values_04;
            value_index = 0;
            owner->entries_25C = header;

            entry = header->entries_18;
            for (i = 0; i < count; i++) {
                entry->resource_0C = field_record_model_textures(&entry->handle_08, backref, i);
                if (entry->handle_08 != 0) {
                    texture_cache_register_list(entry->handle_08);
                }

                if (entry->resource_0C != 0) {
                    s32 type;

                    if (type_count > i + 8) {
                        type = *type_cursor;
                    } else {
                        type = 6;
                    }

                    switch (type) {
                    case 0:
                        if (value_count > value_index) {
                            entry->value_10 = *value_cursor;
                            value_cursor++;
                            value_index++;
                        } else {
                            entry->value_10 = 0;
                        }

                        if (value_count > value_index) {
                            entry->value_14 = *value_cursor;
                            value_cursor++;
                            value_index++;
                        } else {
                            entry->value_14 = 0;
                        }

                        entry->state_00 = 1;
                        entry->type_02 = 0;
                        entry->field_18 = lbl_80349310;
                        entry->field_1C = lbl_80349310;
                        entry->field_20 = 0;
                        entry->field_24 = 0;
                        break;
                    case 1:
                        entry->state_00 = 1;
                        entry->type_02 = 1;
                        hierarchy_level_mask_flags(entry->resource_0C, 1, -3, 0);
                        entry->field_18 = lbl_80349310;
                        entry->field_20 = 0;
                        entry->field_24 = 0;
                        break;
                    case 2:
                        entry->state_00 = 1;
                        entry->type_02 = 2;
                        hierarchy_level_mask_flags(entry->resource_0C, 1, -3, 0);
                        entry->field_18 = lbl_80349310;
                        entry->field_20 = 0;
                        entry->field_24 = 0;
                        break;
                    case 3: {
                        Fn800D1324Point point;

                        entry->state_00 = 0;
                        entry->field_04 = lbl_80349338;
                        entry->type_02 = 3;
                        point.x = 0x20;
                        point.y = 0x20;
                        entry->field_20 = texture_slot_acquire(&uv_manager, entry->resource_0C, entry->handle_08, entry->handle_08, &point);
                        entry->field_24 = texture_slot_allocate_placeholder();
                        break;
                    }
                    case 4:
                        entry->state_00 = 1;
                        entry->type_02 = 4;
                        break;
                    case 5:
                        entry->state_00 = (event_flag_bits[0x38] >> 22) & 1;
                        entry->type_02 = 5;
                        entry->field_20 = 0;
                        entry->field_24 = 0;
                        break;
                    default:
                        entry->state_00 = 0;
                        entry->type_02 = type;
                        break;
                    }
                    type_cursor++;
                } else {
                    debug_print_compiled_out(lbl_802B1538, i);
                    break;
                }

                entry++;
            }
        } else {
            count = 0;
        }

        owner->count_218 = count;
    } else {
        owner->count_218 = 0;
    }
}
