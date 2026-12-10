typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

/* Party record table entry (4 bytes). */
typedef struct PartyRecord {
    s16 kind;
    s16 value;
} PartyRecord;

/* Task state driven by ship_resource_transfer_task (same layout as its Fn801355A4State). */
typedef struct PartyRowTask {
    u8 pad0[0x19];
    u8 state;
    u8 pad1[2];
    u8 timer;
    u8 pad2[7];
    PartyRecord *slot_a;
    PartyRecord *slot_b;
} PartyRowTask;

typedef struct PartyRowOwner {
    u8 pad0[0x0C];
    PartyRowTask *task;
} PartyRowOwner;

extern u8 *ship_party_record(void);
extern void ship_rank_panel_set_row_count(s8 value);
extern void ship_rank_panel_set_byte0(u8 value);
extern void ship_rank_panel_set_selection(s8 selection);
extern s32 ship_rank_panel_flag_set(void); /* retail caller compares signed (cmpwi), as in ship_resource_transfer_task */
extern s32 ship_rank_panel_in_modes_13_16(void);
extern void ship_command_records_decode(void *records, s32 count, u32 *out0, u32 *out1);
extern void ship_rank_panel_cache_words(u32 *values);
extern void ship_rank_panel_set_selection_block(const u32 *values);
extern void ship_rank_panel_recolour_and_publish(void);
extern void ship_rank_panel_set_mode(u8 value);
extern PartyRowTask *task_create_payload_after_current(void *parent, void (*callback)(void), s32 size);
extern void ship_resource_transfer_task(void);

extern s32 ship_menu_published_second;
extern s32 ship_menu_published_first;
extern PartyRecord *ship_scene_buffer;
extern void *window_task_layer;
extern PartyRowOwner ship_battle_menu;

static inline PartyRecord *get_record(s32 index) {
    PartyRecord *record = 0;
    if (index >= 0) record = &ship_scene_buffer[index];
    return record;
}

static inline s32 party_rows(void) {
    s32 count = 0;
    s8 *party = (s8 *)ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) break;
        }
    }
    return count * 2;
}

static inline void submit(u32 *types, u32 *values) {
    if (types == 0) return;
    if (values == 0) return;
    ship_rank_panel_cache_words(types);
    ship_rank_panel_set_selection_block(values);
}

static inline void bind_slots(PartyRowTask *task, PartyRecord *first, PartyRecord *second) {
    if (task != 0) {
        task->slot_a = first;
        task->slot_b = second;
    }
}

static inline void attach_task(PartyRowOwner *owner, PartyRecord *first, PartyRecord *second) {
    PartyRowTask *task;
    if (owner == 0) return;
    if (first == 0) return;
    if (second == 0) return;
    if (owner->task == 0) {
        task = task_create_payload_after_current(window_task_layer, ship_resource_transfer_task, 8);
        owner->task = task;
        if (task != 0) task->state = 0;
    }
    task = owner->task;
    if (task != 0) bind_slots(task, first, second);
}

void ship_party_menu_rows(void) {
    u32 values[8];
    u32 types[8];
    s32 rows;
    s32 count;
    s32 ready;
    s8 *party;
    PartyRecord *first;
    PartyRecord *second;

    count = 0;
    party = (s8 *)ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if (party[count] < 0) break;
        }
    }
    rows = party_rows();

    ship_rank_panel_set_row_count(count);
    ship_rank_panel_set_byte0(0);
    ship_rank_panel_set_selection(-1);
    ready = 0;
    if (!ship_rank_panel_flag_set() && !ship_rank_panel_in_modes_13_16()) ready = 1;
    if (ready) {
        first = get_record(ship_menu_published_first);
        if (first != 0) {
            ship_command_records_decode(first, rows, types, values);
            submit(types, values);
        }
        ship_rank_panel_recolour_and_publish();
        ship_rank_panel_set_mode(0);
    }
    /* Retail tests the owner's address before building the records (an
     * always-true guard it executes; kept as recovered redundant flow). */
    if (&ship_battle_menu != 0) {
        first = 0;
        if (ship_menu_published_first >= 0) first = &ship_scene_buffer[ship_menu_published_first];
        second = 0;
        if (ship_menu_published_second >= 0) second = &ship_scene_buffer[ship_menu_published_second];
        attach_task(&ship_battle_menu, first, second);
    }
}
