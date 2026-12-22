typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ManshipRecordLoadShip {
    u8 pad_000[0x17A];
    u16 id_17A;
} ManshipRecordLoadShip;

typedef struct ManshipRecordLoadTable {
    u16 ids_00[0x40];
    u8 records_80[0x40][0x2E];
} ManshipRecordLoadTable;

typedef struct ManshipRecordLoadField {
    u8 pad_00[0x38];
    f32 x_38;
    u8 pad_3C[4];
    f32 z_40;
} ManshipRecordLoadField;

extern const char manship_load_message[];
extern s32 manship_record_offsets[0x2E];
extern u8 manship_record_state[0x70];
extern ManshipRecordLoadShip *manship_record_ships[0x40];
extern s32 manship_record_new;
extern s32 manship_record_count;
extern ManshipRecordLoadField *player_actor;
extern ManshipRecordLoadTable *manship_records;

extern s32 table_find_fixed_width(void *table, void *key, s32 count, s32 size);
extern void fn_8025CB24(char *dst, const char *fmt, ...);
extern void debug_print_compiled_out(char *format, ...);

u8 *manship_record_load(ManshipRecordLoadShip *ship)
{
    s32 i;
    s32 index;
    u16 empty;
    char text[0x34];
    u8 *record;

    for (i = 0; i < 0x70; i++) {
        manship_record_state[i] = 0;
    }
    for (i = 0; i < 0x40; i++) {
        if (manship_record_ships[i] == 0) {
            manship_record_ships[i] = ship;
            break;
        }
    }
    index = table_find_fixed_width(manship_records, &ship->id_17A, 0x40, 2);
    if (index == -1) {
        empty = 0;
        index = table_find_fixed_width(manship_records, &empty, 0x40, 2);
        if (index == -1) {
            fn_8025CB24(text, manship_load_message, (s32)player_actor->x_38, (s32)player_actor->z_40, ship->id_17A);
            debug_print_compiled_out(text);
            return 0;
        }
        manship_records->ids_00[index] = ship->id_17A;
        manship_record_new = 1;
        manship_record_count++;
    } else {
        record = (u8 *)manship_records + (index * 0x2E + 0x80);
        for (i = 0; i < 0x2E; i++) {
            manship_record_state[manship_record_offsets[i]] = *record++;
        }
        manship_record_new = 0;
    }
    manship_record_state[0] = 1;
    return manship_record_state;
}
