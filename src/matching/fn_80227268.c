typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct Fn80227268Slot {
    u32 id_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
} Fn80227268Slot;

typedef struct Fn80227268Record {
    u32 field_00;
    u32 field_04;
    s32 field_08;
    Fn80227268Slot *slot_0c;
    s32 references_10;
    u32 field_14;
} Fn80227268Record;

typedef struct Fn80227268Args {
    u32 field_00;
    u16 field_04;
    u16 field_06;
} Fn80227268Args;

extern Fn80227268Record *texture_cache_records;
extern s32 render_texture_live_count;

extern s32 render_texture_take_free_record(Fn80227268Record **record, Fn80227268Slot **slot);
extern s32 render_texture_build_new_record(Fn80227268Record *record, Fn80227268Args *args);
extern void render_texture_pack_hardware_words(Fn80227268Record *record);
extern void texture_cache_clear_record(Fn80227268Record *record);

Fn80227268Record *texture_cache_create_empty(u32 id, u16 arg1, u16 arg2, u16 arg3) {
    Fn80227268Record *record;
    Fn80227268Slot *slot;
    Fn80227268Args args;
    s32 i;

    if (id > 0xFFFFFFEFU) {
        return 0;
    }

    record = texture_cache_records;
    for (i = 0; i < 0x400; i++, record++) {
        slot = record->slot_0c;

        if (slot != 0 && slot->id_00 == id) {
            record->references_10++;
            record->slot_0c->field_44++;
            return record;
        }
    }

    if (render_texture_take_free_record(&record, &slot) == -1) {
        return 0;
    }

    record->slot_0c = slot;
    args.field_00 = arg1;
    args.field_04 = arg2;
    args.field_06 = arg3;
    if (render_texture_build_new_record(record, &args) == -1) {
        texture_cache_clear_record(record);
        return 0;
    }

    if (id != 0xFFFFFFFFU) {
        record->slot_0c->id_00 = id;
    }
    render_texture_pack_hardware_words(record);
    record->field_08 = -1;
    record->slot_0c->field_44 = 1;
    record->references_10 = 1;
    render_texture_live_count++;
    return record;
}
