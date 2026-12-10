typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

extern f32 ladder_motion_rate;
extern const f32 lbl_80349D44;
extern s32 player_climbing_flag;
extern s32 ladder_wait_ignore_stick;
extern u8 event_flag_bits[];
extern void *pad_record_table[];
extern void *player_climb_volume;

extern void words_copy_block(void *destination, const void *source, s32 size);
extern void follower_place_beside_ship(void *state);
extern void follower_sample_offset(void *output, void *state, void *animation, f32 frame);
extern void player_object_draw(void *state);
extern void actor_note_selected_change(s32 event, void *state);
extern void sound_effect_play(s32 first, s32 second, s32 third);

void player_ladder_hold(void *state) {
    u8 *bytes;
    u8 output[0x24];
    u8 local[0x24];
    s16 value;
    s32 state_value;

    bytes = (u8 *)state;
    *(f32 *)(bytes + 0x190) = ladder_motion_rate;
    words_copy_block(local, bytes + 0x38, 0x24);
    words_copy_block(bytes + 0x38, bytes + 0x104, 0x24);
    follower_place_beside_ship(state);
    follower_sample_offset(output, state, *(void **)(bytes + 0xE8), *(f32 *)(bytes + 0x18C));
    player_object_draw(state);
    player_climbing_flag = 1;
    words_copy_block(bytes + 0x38, local, 0x24);

    *(f32 *)(output + 0x0) = lbl_80349D44;
    *(f32 *)(output + 0x8) = lbl_80349D44;
    *(f32 *)(bytes + 0x38) = *(f32 *)(bytes + 0x104) + *(f32 *)(output + 0x0);
    *(f32 *)(bytes + 0x3C) = *(f32 *)(bytes + 0x108) + *(f32 *)(output + 0x4);
    *(f32 *)(bytes + 0x40) = *(f32 *)(bytes + 0x10C) + *(f32 *)(output + 0x8);
    *(s32 *)(bytes + 0x44) = *(s32 *)(bytes + 0x110) + *(s32 *)(output + 0xC);
    *(s32 *)(bytes + 0x48) = *(s32 *)(bytes + 0x114) + *(s32 *)(output + 0x10);
    *(s32 *)(bytes + 0x4C) = *(s32 *)(bytes + 0x118) + *(s32 *)(output + 0x14);

    state_value = *(u16 *)(bytes + 0x172);
    if (state_value == 2) {
        goto state_2;
    }
    if (state_value >= 2) {
        goto state_high;
    }
    if (state_value == 0) {
        goto state_0;
    }
    if (state_value >= 0) {
        goto state_1;
    }
    goto done;

state_high:
    if (state_value == 0x10) {
        goto state_10;
    }
    goto done;

state_0:
        if (*(u16 *)((u8 *)player_climb_volume + 0x12) == 0x0E) {
            *(u16 *)(bytes + 0x172) = 1;
        } else {
            *(u16 *)(bytes + 0x172) = 2;
        }
    goto done;

state_1:
    value = *(s16 *)((u8 *)pad_record_table[0] + 0x16);
    if (value < 0) {
        actor_note_selected_change(0x1B, state);
        sound_effect_play(0xF, 5, 0x1B);
        *(u16 *)(bytes + 0x172) = 0x10;
        goto done;
    }
    if (value <= 0x40) {
        goto done;
    }
    ladder_wait_ignore_stick = 1;
    *(s32 *)(event_flag_bits + 0x88) &= ~1;
    *(s32 *)(bytes + 0x198) = 1;
    *(s32 *)(bytes + 0x19C) = 0;
    *(s32 *)(bytes + 0x19C) = 1;
    *(u16 *)(bytes + 0x170) = 8;
    *(u16 *)(bytes + 0x172) = 0;
    goto done;

state_2:
    value = *(s16 *)((u8 *)pad_record_table[0] + 0x16);
    if (value > 0) {
        actor_note_selected_change(0x1C, state);
        sound_effect_play(0xF, 5, 0x1B);
        *(u16 *)(bytes + 0x172) = 0x10;
    goto done;

}
    if (value >= -0x40) {
        goto done;
    }
    ladder_wait_ignore_stick = 1;
    *(s32 *)(event_flag_bits + 0x88) &= ~1;
    *(s32 *)(bytes + 0x198) = 1;
    *(s32 *)(bytes + 0x19C) = 0;
    *(s32 *)(bytes + 0x19C) = 1;
    *(u16 *)(bytes + 0x170) = 8;
    *(u16 *)(bytes + 0x172) = 0;
    goto done;

state_10:
    if (*(s32 *)(bytes + 0x198) != 1) {
        goto done;
    }
        *(f32 *)(bytes + 0x104) = *(f32 *)(bytes + 0x38);
        *(f32 *)(bytes + 0x108) = *(f32 *)(bytes + 0x3C);
        *(f32 *)(bytes + 0x10C) = *(f32 *)(bytes + 0x40);
        *(s32 *)(bytes + 0x110) = *(s32 *)(bytes + 0x44);
        *(s32 *)(bytes + 0x114) = *(s32 *)(bytes + 0x48);
        *(s32 *)(bytes + 0x118) = *(s32 *)(bytes + 0x4C);
        value = *(s16 *)((u8 *)pad_record_table[0] + 0x16);
        if (value == 0) {
            actor_note_selected_change(0x1D, state);
            *(u16 *)(bytes + 0x170) = 8;
            *(u16 *)(bytes + 0x172) = 0;
        } else if (value > 0) {
            sound_effect_play(0xF, 5, 0x1B);
            actor_note_selected_change(0x1C, state);
            *(f32 *)(bytes + 0x18C) = ladder_motion_rate;
            *(u16 *)(bytes + 0x170) = 7;
            *(u16 *)(bytes + 0x172) = 0;
        } else {
            sound_effect_play(0xF, 5, 0x1B);
            actor_note_selected_change(0x1B, state);
            *(f32 *)(bytes + 0x18C) = ladder_motion_rate;
            *(u16 *)(bytes + 0x170) = 7;
            *(u16 *)(bytes + 0x172) = 0;
        }
done:
    ;
}
