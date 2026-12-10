typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct Actor {
    u8 unknown_00[0xE];
    s16 flags_0E;
    s32 unknown_10;
    s32 value_14, value_18;
    u32 flags_1C;
    u8 unknown_20[0xDE];
    s8 value_FE, value_FF;
    u8 choice;
} Actor;

typedef struct Row {
    s16 character, value_14, value_18, value_FE, value_FF, status;
    u8 choice, unknown_0D;
} Row;

typedef struct Panel {
    u8 active, unknown_01;
    Row rows[4];
} Panel;

extern Actor *battle_members[];
extern u8 game_progress[];
extern void battle_status_text_create_task(Panel *);

void battle_party_slot_character_id(Panel *panel)
{
    int i;
    panel->active = 0;
    for (i = 0; i < 4; i++) {
        Actor *actor = battle_members[i];
        if (actor != 0) {
            s16 status = 0;
            u32 flags;
            s16 other;
            /* party slot i -> character id; each character record is 0x5C bytes */
            s8 character = (s8)game_progress[0x328 + i];
            Row *row = &panel->rows[i];
            row->character = *(s8 *)(game_progress + character * 92 + 0xB);
            row->value_14 = actor->value_14;
            row->value_18 = actor->value_18;
            row->value_FE = actor->value_FE;
            row->value_FF = actor->value_FF;
            row->choice = battle_members[i]->choice;
            flags = actor->flags_1C;
            if (flags & 0x80) status += 1;
            if (flags & 0x100) status += 2;
            if (flags & 0x200) status += 4;
            if (flags & 0x400) status += 8;
            if (flags & 0x800) status += 16;
            if (flags & 0x1000) status += 32;
            if (flags & 0x4000) status += 64;
            other = actor->flags_0E;
            if (other & 1) status |= 0x80;
            if (other & 2) status |= 0x80;
            if (other & 8) status |= 0x80;
            if (other & 0x10) status |= 0x80;
            if (other & 4) status |= 0x100;
            if (other & 0x20) status |= 0x200;
            if (other & 0x40) status |= 0x200;
            if (other & 0x80) status |= 0x200;
            if (other & 0x100) status |= 0x200;
            if (other & 0x200) status |= 0x400;
            row->status = status;
        }
    }
    battle_status_text_create_task(panel);
}
