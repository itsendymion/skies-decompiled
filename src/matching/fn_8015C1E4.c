typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8015C1E4Slot {
    s8 kind_00;
    s8 side_01;
    u8 pad_02[5];
    s8 held_07;
    u8 pad_08[8];
} Fn8015C1E4Slot;

typedef struct Fn8015C1E4Player {
    s16 count_00;
    u8 pad_02[0x0A];
    s32 score_0C;
    Fn8015C1E4Slot slots_10[8];
} Fn8015C1E4Player;

typedef struct Fn8015C1E4Actor {
    u8 pad_00[0x10];
    void *partner_10;
} Fn8015C1E4Actor;

typedef struct Fn8015C1E4Model {
    u8 pad_00[0x1E4];
    Fn8015C1E4Actor *actor_1E4;
} Fn8015C1E4Model;

typedef struct Fn8015C1E4Object {
    u8 pad_00[0x24];
    Fn8015C1E4Model *model_24;
} Fn8015C1E4Object;

typedef struct Fn8015C1E4Match {
    u8 pad_00[0x20];
    s32 opponent_20;
} Fn8015C1E4Match;

extern Fn8015C1E4Player ship_side_entries[2];
extern u8 *ship_battle_table;
extern s32 ship_route_entry_index;
extern Fn8015C1E4Match *ship_route_entry;
extern s32 ship_acting_side;
extern s32 ship_scoring_side;
extern s32 ship_party_side_index;
extern s32 ship_enemy_side_index;
extern s32 lbl_803472B8;
__declspec(section ".sdata") extern Fn8015C1E4Object *ship_side_objects[2];
__declspec(section ".sdata") extern Fn8015C1E4Actor *ship_side_aux_blocks[2];
extern s8 script_byte_variables[];
extern char ship_transition_error[];

extern void ship_resolve_slot_after_play(s32 table, s32 side);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void ship_crew_status_flags(s32 side);
extern Fn8015C1E4Object *field_record_spawned_object(unsigned int id);
extern void debug_print_compiled_out(char *format, ...);

void ship_battle_setup_sides(void)
{
    Fn8015C1E4Player *player;
    Fn8015C1E4Slot *slots;
    s32 first;
    s32 second;
    s32 count;
    s32 i;
    s32 value;
    Fn8015C1E4Object *object;

    ship_resolve_slot_after_play(ship_route_entry_index, 0);
    words_copy_block(&ship_side_entries[0], ship_battle_table + 0xA24, 0x90);
    ship_resolve_slot_after_play(ship_route_entry_index, 1);
    words_copy_block(&ship_side_entries[1], ship_battle_table + 0xA24, 0x90);
    ship_crew_status_flags(0);
    ship_crew_status_flags(1);
    if (ship_side_entries[0].slots_10[0].side_01 == 0) {
        ship_acting_side = 0;
        ship_scoring_side = 1;
        ship_party_side_index = 0;
        ship_enemy_side_index = 1;
        first = 0;
        second = ship_route_entry->opponent_20;
        lbl_803472B8 = 0;
    } else {
        ship_acting_side = 1;
        ship_scoring_side = 0;
        ship_party_side_index = 1;
        ship_enemy_side_index = 0;
        first = ship_route_entry->opponent_20;
        second = 0;
        lbl_803472B8 = 1;
    }
    player = &ship_side_entries[ship_acting_side];
    count = player->count_00;
    slots = player->slots_10;
    for (i = 0; i < count; i++) {
        if (slots[i].kind_00 == 0) {
            if (slots[i].held_07 != 0) {
                script_byte_variables[0x10D] = 1;
                slots[i].kind_00 = 8;
            } else {
                slots[i].kind_00 = 8;
            }
            break;
        }
    }
    value = ship_side_entries[ship_acting_side].score_0C / 100;
    if (value > 0xFF) {
        value = 0xFF;
    }
    script_byte_variables[0x111] = (u8)value;
    value = ship_side_entries[ship_scoring_side].score_0C / 100;
    if (value > 0xFF) {
        value = 0xFF;
    }
    /* unsigned level byte (0..255) into the s8-declared shared table; retail keeps
       the lookup key copy below this store */
    script_byte_variables[0x112] = (u8)value;
    object = field_record_spawned_object(first);
    ship_side_objects[0] = object;
    if (object == 0) {
        debug_print_compiled_out(ship_transition_error, first);
    }
    ship_side_aux_blocks[0] = ship_side_objects[0]->model_24->actor_1E4;
    object = field_record_spawned_object(second);
    ship_side_objects[1] = object;
    if (object == 0) {
        debug_print_compiled_out(ship_transition_error, second);
    }
    ship_side_aux_blocks[1] = ship_side_objects[1]->model_24->actor_1E4;
    ship_side_aux_blocks[0]->partner_10 = ship_side_objects[1];
    ship_side_aux_blocks[1]->partner_10 = ship_side_objects[0];
}
