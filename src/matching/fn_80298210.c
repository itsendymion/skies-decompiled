typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80298210Record {
    u32 field00;
    u32 field04;
    u32 field08;
    void *object;
    u32 field10;
    u32 field14;
} Fn80298210Record;

typedef struct Fn80298210Slot {
    u32 value;
    unsigned char pad04[0x44];
} Fn80298210Slot;

typedef struct Fn80298210ErrorState {
    u32 field00;
    u32 field04;
    s32 error;
} Fn80298210ErrorState;

extern s32 texture_record_count;
extern Fn80298210Record *texture_record_table;
extern s32 texture_slot_count;
extern Fn80298210Slot *texture_slot_table;
extern Fn80298210ErrorState texture_cache_error;

int render_texture_take_free_record(Fn80298210Record **out_record, Fn80298210Slot **out_slot) {
    s32 i;
    Fn80298210Record *record;
    s32 result;

    *out_record = 0;
    record = texture_record_table;
    for (i = 0; i < texture_record_count; record++, i++) {
        if (record->object == 0) {
            *out_record = record;
            result = i;
            break;
        }
    }

    if (*out_record == 0) {
        texture_cache_error.error = 7;
        return -1;
    }

    if (out_slot != 0) {
        s32 j;
        Fn80298210Slot *slot;

        *out_slot = 0;
        slot = texture_slot_table;
        for (j = 0; j < texture_slot_count; slot++, j++) {
            if (slot->value == 0xFFFFFFFFU) {
                *out_slot = slot;
                break;
            }
        }
        if (*out_slot == 0) {
            texture_cache_error.error = 7;
            return -1;
        }
        return result;
    }
    return result;
}
