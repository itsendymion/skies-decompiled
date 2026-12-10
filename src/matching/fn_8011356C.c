typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

extern const f32 lbl_80349D40;
extern s32 ladder_wait_ignore_stick;
extern void *pad_record_table[];

extern void player_object_draw_with_follower(void *state);
extern void actor_note_selected_change(s32 event, void *state);
extern void sound_effect_play(s32 first, s32 second, s32 third);

void player_ladder_wait_step(void *state) {
    s16 value;
    u8 *bytes;

    bytes = (u8 *)state;
    *(f32 *)(bytes + 0x190) = lbl_80349D40;
    player_object_draw_with_follower(state);
    if (ladder_wait_ignore_stick == 0) {
        value = *(s16 *)((u8 *)pad_record_table[0] + 0x16);
        if (value > 0) {
            actor_note_selected_change(0x1c, state);
            sound_effect_play(0xf, 5, 0x1b);
            *(u16 *)(bytes + 0x170) = 7;
            *(u16 *)(bytes + 0x172) = 0;
        } else if (value < 0) {
            actor_note_selected_change(0x1b, state);
            sound_effect_play(0xf, 5, 0x1b);
            *(u16 *)(bytes + 0x170) = 7;
            *(u16 *)(bytes + 0x172) = 0;
        }
    }
    ladder_wait_ignore_stick = 0;
}
