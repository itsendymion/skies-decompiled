typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleMusicMoodTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    s32 *menu_24;
} BattleMusicMoodTaskTask;

extern u8 *battle_members[];
extern s16 battle_slot_characters[];
extern s16 battle_music_mood_characters[];
extern s32 boss_music_m0462_layout;
extern void *battle_helper_task;

extern void *arena_allocate_tracked(s32 size);
extern s32 party_is_healthy(void);
extern u8 *battle_enemy_config_lookup(s32 id);
extern s32 battle_slot_is_able(s8 index);
extern s32 music_queue_request_list(s32 first, s32 count, ...);
extern void sound_request_stop_by_id(s32 enabled);

void battle_music_mood_task(BattleMusicMoodTaskTask *task)
{
    s32 i;
    s32 total_max;
    s32 total_hp;
    s32 hp_total;
    s32 price_total;
    s32 hp;
    s32 max;
    s16 item;
    u8 *member;

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        task->menu_24 = arena_allocate_tracked(4);
        for (i = 0; i < 12; i++) {
            battle_music_mood_characters[i] = battle_slot_characters[i];
        }
    case 1:
        if (party_is_healthy() != 0) {
            task->state_19 = 2;
        } else {
            task->state_19 = 3;
        }
        break;
    case 3:
        total_max = 0;
        total_hp = 0;
        for (i = 0; i < 4; i++) {
            member = battle_members[i];
            if (member != 0) {
                max = *(s32 *)(member + 0x18);
                hp = *(s32 *)(member + 0x14);
                if ((f32)hp / (f32)max < 0.25f) {
                    return;
                }
                total_max += max;
                total_hp += hp;
            }
        }
        if ((f32)total_hp / (f32)total_max < 0.75) {
            return;
        }
        price_total = 1;
        hp_total = 0;
        for (i = 4; i <= 11; i++) {
            item = battle_music_mood_characters[i];
            if (item != -1 && item >= 0x80) {
                price_total += *(s32 *)(battle_enemy_config_lookup(item & 0xFF) + 0x24);
                if (battle_slot_is_able(i) != 0) {
                    hp_total += *(s32 *)(battle_members[i] + 0x14);
                }
            }
        }
        if ((f32)hp_total / (f32)price_total >= 0.3) {
            goto rested;
        }
        task->state_19 = 4;
        if (boss_music_m0462_layout == 1) {
            *task->menu_24 = music_queue_request_list(0, 5, 4, 0xE, 4, 8, 4, 9, 4, 10, 4, 0xB);
        } else {
            *task->menu_24 = music_queue_request_list(0, 3, 4, 0xB, 4, 6, 4, 7);
        }
        break;
    rested:
        task->state_19 = 2;
        if (boss_music_m0462_layout != 1) {
            *task->menu_24 = music_queue_request_list(0, 5, 4, 10, 4, 0, 4, 1, 4, 2, 4, 3);
        }
        break;
    case 4:
        total_max = 0;
        total_hp = 0;
        for (i = 0; i < 4; i++) {
            member = battle_members[i];
            if (member != 0) {
                max = *(s32 *)(member + 0x18);
                hp = *(s32 *)(member + 0x14);
                if ((f32)hp / (f32)max < 0.25f) {
                    goto weak;
                }
                total_max += max;
                total_hp += hp;
            }
        }
        if ((f32)total_hp / (f32)total_max < 0.4) {
            goto weak;
        }
        price_total = 1;
        hp_total = 0;
        for (i = 4; i <= 11; i++) {
            item = battle_music_mood_characters[i];
            if (item != -1 && item >= 0x80) {
                price_total += *(s32 *)(battle_enemy_config_lookup(item & 0xFF) + 0x24);
                if (battle_slot_is_able(i) != 0) {
                    hp_total += *(s32 *)(battle_members[i] + 0x14);
                }
            }
        }
        if ((f32)hp_total / (f32)price_total >= 0.5) {
            goto recovered;
        }
        break;
    weak:
        task->state_19 = 3;
        if (boss_music_m0462_layout == 1) {
            *task->menu_24 = music_queue_request_list(0, 9, 4, 0xD, 4, 0, 4, 1, 4, 2, 4, 3, 4, 4, 4, 5, 4, 6, 4, 7);
        } else {
            *task->menu_24 = music_queue_request_list(0, 3, 4, 8, 4, 4, 4, 5);
        }
        break;
    recovered:
        task->state_19 = 2;
        if (boss_music_m0462_layout == 1) {
            *task->menu_24 = music_queue_request_list(0, 9, 4, 0xD, 4, 0, 4, 1, 4, 2, 4, 3, 4, 4, 4, 5, 4, 6, 4, 7);
        } else {
            *task->menu_24 = music_queue_request_list(0, 5, 4, 9, 4, 0, 4, 1, 4, 2, 4, 3);
        }
        break;
    default:
        total_max = 0;
        total_hp = 0;
        for (i = 0; i < 4; i++) {
            member = battle_members[i];
            if (member != 0) {
                max = *(s32 *)(member + 0x18);
                hp = *(s32 *)(member + 0x14);
                if ((f32)hp / (f32)max < 0.25f) {
                    goto low;
                }
                total_max += max;
                total_hp += hp;
            }
        }
        if ((f32)total_hp / (f32)total_max < 0.4) {
            goto low;
        }
        price_total = 1;
        hp_total = 0;
        for (i = 4; i <= 11; i++) {
            item = battle_music_mood_characters[i];
            if (item != -1 && item >= 0x80) {
                price_total += *(s32 *)(battle_enemy_config_lookup(item & 0xFF) + 0x24);
                if (battle_slot_is_able(i) != 0) {
                    hp_total += *(s32 *)(battle_members[i] + 0x14);
                }
            }
        }
        if ((f32)hp_total / (f32)price_total < 0.5) {
            goto short_of_items;
        }
        break;
    low:
        task->state_19 = 3;
        if (boss_music_m0462_layout != 1) {
            *task->menu_24 = music_queue_request_list(0, 3, 4, 0xC, 4, 4, 4, 5);
        }
        break;
    short_of_items:
        task->state_19 = 4;
        if (boss_music_m0462_layout == 1) {
            *task->menu_24 = music_queue_request_list(0, 5, 4, 0xE, 4, 8, 4, 9, 4, 10, 4, 0xB);
        } else {
            *task->menu_24 = music_queue_request_list(0, 3, 4, 0xD, 4, 6, 4, 7);
        }
        break;
    case 0xFF:
        sound_request_stop_by_id(1);
        task->flags_18 |= 0x40;
        battle_helper_task = 0;
        break;
    }
}
