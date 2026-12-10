typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

typedef struct SelectionPayload {
    u8 field_00;
    s8 active;
} SelectionPayload;

typedef struct SelectionTask {
    u8 field_00[0x24];
    SelectionPayload* payload;
} SelectionTask;

extern SelectionTask* ship_rank_panel;

u32 ship_rank_panel_flag_set(void) {
    return ship_rank_panel->payload->active != 0;
}
