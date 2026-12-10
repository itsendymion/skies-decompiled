typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8008F9B8Ship {
    u8 pad_000[0x17A];
    u16 id_17A;
} Fn8008F9B8Ship;

typedef struct Fn8008F9B8Table {
    u16 ids_00[0x40];
    u8 records_80[0x40][0x2E];
} Fn8008F9B8Table;

typedef struct Fn8008F9B8Field {
    u8 pad_00[0x38];
    f32 x_38;
    u8 pad_3C[4];
    f32 z_40;
} Fn8008F9B8Field;

typedef struct Fn8008F9B8Scene {
    u8 pad_00[0x18];
    s32 state_18;
} Fn8008F9B8Scene;

extern const char manship_store_message[];
extern const char manship_release_message[];
extern s32 manship_record_offsets[0x2E];
extern Fn8008F9B8Ship *manship_record_ships[0x40];
extern Fn8008F9B8Scene main_mode_states;
extern s32 manship_record_count;
extern Fn8008F9B8Field *player_actor;
extern Fn8008F9B8Table *lbl_80347468;

extern s32 table_find_fixed_width(void *table, void *key, s32 count, s32 size);
extern void fn_8025CB24(char *dst, const char *fmt, ...);
extern void debug_print_compiled_out(char *format, ...);

void manship_record_store_or_release(s16 id, u8 *source)
{
    u16 key;
    s32 index;
    s32 i;
    u8 *record;

    key = id;
    if (main_mode_states.state_18 != 8) {
        index = table_find_fixed_width(lbl_80347468, &key, 0x40, 2);
        if (index == -1) {
            char text[0x34];

            fn_8025CB24(text, manship_store_message, (s32)player_actor->x_38, (s32)player_actor->z_40);
            debug_print_compiled_out(text);
            return;
        }
        record = (u8 *)lbl_80347468 + (index * 0x2E + 0x80);
        for (i = 0; i < 0x2E; i++) {
            *record++ = source[manship_record_offsets[i]];
        }
    } else {
        index = table_find_fixed_width(lbl_80347468, &key, 0x40, 2);
        if (index == -1) {
            char text[0x34];

            fn_8025CB24(text, manship_release_message, (s32)player_actor->x_38, (s32)player_actor->z_40);
            debug_print_compiled_out(text);
            return;
        }
        lbl_80347468->ids_00[index] = 0;
        manship_record_count--;
    }
    for (i = 0; i < 0x40; i++) {
        if (manship_record_ships[i] != 0 && manship_record_ships[i]->id_17A == key) {
            manship_record_ships[i] = 0;
            break;
        }
    }
}
