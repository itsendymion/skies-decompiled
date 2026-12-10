typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80132458Record {
    s8 phase_00;
    s8 pad_01;
    s8 field_02;
    s8 field_03;
    s8 field_04;
    u8 pad_05[3];
    f32 field_08;
    s32 field_0C;
    s32 field_10;
    u8 pad_14[4];
    void *field_18;
    s32 field_1C;
    u8 pad_20[8];
    s32 field_28;
    s32 field_2C;
    u8 pad_30[4];
    void *field_34;
    s32 field_38;
    s32 field_3C;
    s8 field_40;
    u8 pad_41[3];
    s32 field_44;
    s32 field_48;
    u8 pad_4C[4];
    void *field_50;
    s32 field_54;
    u8 pad_58[8];
    s32 field_60;
    s32 field_64;
    u8 pad_68[4];
    void *field_6C;
    s32 field_70;
} Fn80132458Record;

typedef struct Fn80132458Root {
    u8 pad_00[0x24];
    Fn80132458Record *record_24;
    u32 *handles_28;
} Fn80132458Root;

typedef struct Fn80132458Source {
    u8 pad_00[0x20];
    void *value_20;
} Fn80132458Source;

typedef struct Fn80132458Owner {
    u8 pad_00[4];
    Fn80132458Source *source_04;
} Fn80132458Owner;

typedef struct Fn80132458Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
} Fn80132458Task;

extern Fn80132458Root *ship_third_panel;
extern void *ship_hud_sprites1;
extern Fn80132458Owner *ship_hud_model6;
extern const f32 lbl_8034A5C8;

extern void *arena_allocate_tracked(s32 size);
extern u32 sprite_file_find_group(void *table, s32 index);
extern void ship_third_panel_draw(void);

void ship_third_panel_task(Fn80132458Task *task)
{
    switch (task->state_19) {
    case 0:
    case 254:
        ship_third_panel->handles_28 = arena_allocate_tracked(0xC);
        ship_third_panel->handles_28[0] = sprite_file_find_group(ship_hud_sprites1, 0);
        ship_third_panel->handles_28[1] = sprite_file_find_group(ship_hud_sprites1, 1);
        ship_third_panel->handles_28[2] = sprite_file_find_group(ship_hud_sprites1, 2);
        ship_third_panel->record_24->field_02 = 0xF;
        ship_third_panel->record_24->field_03 = 5;
        ship_third_panel->record_24->field_04 = -1;
        ship_third_panel->record_24->field_08 = lbl_8034A5C8;
        ship_third_panel->record_24->field_0C = 10000;
        ship_third_panel->record_24->field_10 = 40000;
        ship_third_panel->record_24->field_18 = ship_hud_model6->source_04->value_20;
        ship_third_panel->record_24->field_1C = 0;
        ship_third_panel->record_24->field_28 = 20000;
        ship_third_panel->record_24->field_2C = 40000;
        ship_third_panel->record_24->field_34 = ship_hud_model6->source_04->value_20;
        ship_third_panel->record_24->field_38 = 0;
        ship_third_panel->record_24->field_44 = 30000;
        ship_third_panel->record_24->field_48 = 40000;
        ship_third_panel->record_24->field_50 = ship_hud_model6->source_04->value_20;
        ship_third_panel->record_24->field_54 = 0;
        ship_third_panel->record_24->field_60 = 40000;
        ship_third_panel->record_24->field_64 = 40000;
        ship_third_panel->record_24->field_6C = ship_hud_model6->source_04->value_20;
        ship_third_panel->record_24->field_70 = 0;
        ship_third_panel->record_24->field_3C = 1;
        ship_third_panel->record_24->field_40 = 0;
        task->state_19 = 1;
        break;
    case 1:
        if (ship_third_panel->record_24->phase_00 == 0) {
            ship_third_panel_draw();
        }
        break;
    case 2:
        task->state_19 = (u8)-1;
        break;
    case 255:
        task->flags_18 |= 0x40;
        break;
    }
}
