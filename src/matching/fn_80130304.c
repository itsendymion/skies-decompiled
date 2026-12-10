typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;

typedef struct SelectionPayload {
    u8 field_00[0xA4];
    s16 selection;
} SelectionPayload;

typedef struct SelectionTask {
    u8 field_00[0x24];
    SelectionPayload* payload;
} SelectionTask;

extern SelectionTask* ship_rank_panel;

void ship_rank_panel_set_selection(s8 selection) {
    ship_rank_panel->payload->selection = selection;
}
