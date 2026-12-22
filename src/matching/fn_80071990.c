typedef signed short s16;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct BattlePhaseInitState {
    s32 state_00;
    u8 field_04;
    u8 pad_05;
    s16 field_06;
    u8 pad_08[5];
    u8 field_0D;
    u8 field_0E;
    u8 pad_0F;
    u8 pad_10[0x10];
} BattlePhaseInitState;

typedef struct BattlePhaseInitEntry {
    u8 pad_00[4];
    u8 field_04;
    u8 pad_05[3];
    s8 field_08;
    u8 pad_09[7];
} BattlePhaseInitEntry;

extern BattlePhaseInitState battle_command_records[];
extern BattlePhaseInitEntry battle_slots[];
extern void *battle_log_message;
extern s32 battle_previous_selected_slot;
extern s32 battle_selected_slot;
extern s32 battle_turn_slot;
extern u8 acting_battle_slot;
extern s32 current_battle_phase_step;
extern s32 current_battle_phase;
extern u8 battle_round_counter;
extern s32 battle_initiative;
extern u16 battle_turn_wait_bits;
extern u16 battle_step_wait_bits;
extern u16 battle_slot_wait_bits;
extern s32 screen_fading;

extern void battle_gauge_create_tasks(void);
extern void fade_clear_now(void);
extern void fade_request_step_flag(void);
extern void *arena_allocate_tracked(s32 size);

void battle_phase_init(void) {
    s32 index;

    if (screen_fading == 1) {
        return;
    }

    fade_clear_now();
    fade_request_step_flag();
    if (battle_initiative == 0) {
        current_battle_phase = 2;
        current_battle_phase_step = 0;
    } else {
        current_battle_phase = 1;
        current_battle_phase_step = 0;
    }
    battle_gauge_create_tasks();
    battle_turn_slot = 0;
    battle_selected_slot = 0;
    battle_previous_selected_slot = -1;
    acting_battle_slot = 0;
    battle_slot_wait_bits = 0;
    battle_step_wait_bits = 0;
    battle_turn_wait_bits = 0;
    battle_round_counter = 1;
    battle_log_message = arena_allocate_tracked(0x1C);

    index = 0;
    do {
        battle_command_records[index].state_00 = -1;
        battle_command_records[index].field_04 = (u8)index;
        battle_command_records[index].field_06 = -1;
        battle_command_records[index].field_0D = 0;
        battle_command_records[index].field_0E = 0;
        battle_slots[index].field_04 = (u8)index;
        battle_slots[index].field_08 = -1;
        index++;
    } while (index < 12);
}
