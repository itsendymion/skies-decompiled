typedef unsigned char u8;
typedef signed char s8;

typedef struct ShipCommandWheelHighlightStepInner {
    u8 field_00;
    u8 field_01;
    u8 pad_02[3];
    u8 field_05;
    s8 field_06;
    u8 pad_07[0x49];
    int field_50;
    float field_54;
    float field_58;
    u8 field_5c;
    u8 field_5d;
    u8 pad_5e;
    s8 field_5f[8];
} ShipCommandWheelHighlightStepInner;

typedef struct ShipCommandWheelHighlightStepRoot {
    u8 pad_00[0x24];
    ShipCommandWheelHighlightStepInner *inner;
    void **resources;
} ShipCommandWheelHighlightStepRoot;

extern ShipCommandWheelHighlightStepRoot *ship_command_wheel;
extern void *ship_hud_sprites2;

extern void *sprite_file_find_group(void *table, int index);
extern void *sprite_copy_draw_context_head(const void *source);
extern void sprite_arena_release(void *allocation);
extern void ship_command_wheel_layout(void);

/* Mode-8 highlight step of the ship_command_wheel wheel: for each flagged entry,
 * cycles its resource through clones of 18, 19 and 8 on ticks 0..2 and
 * re-lays out the wheel; the caller advances the tick. */
void ship_command_wheel_highlight_step(void) {
    int i;

    for (i = 0; i < 8; i++) {
        if (ship_command_wheel->inner->field_5f[i] == 1) {
            switch (ship_command_wheel->inner->field_50) {
            /* Tick 0: the previous (tick-2) clone is not released (retail leak). */
            case 0:
                ship_command_wheel->inner->field_05 = 0;
                ship_command_wheel->resources[i] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 18));
                ship_command_wheel_layout();
                break;
            case 1:
                sprite_arena_release(ship_command_wheel->resources[i]);
                ship_command_wheel->resources[i] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 19));
                ship_command_wheel_layout();
                break;
            case 2:
                sprite_arena_release(ship_command_wheel->resources[i]);
                ship_command_wheel->resources[i] = sprite_copy_draw_context_head(sprite_file_find_group(ship_hud_sprites2, 8));
                ship_command_wheel_layout();
                break;
            }
        }
    }

    if (ship_command_wheel->inner->field_50 == 2) {
        /* The caller's increment restarts the cycle at tick 0. */
        ship_command_wheel->inner->field_50 = -1;
    }
}
