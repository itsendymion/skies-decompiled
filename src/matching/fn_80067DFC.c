typedef signed short s16;

extern void battle_stage_load_entry_records(s16* arg0);
extern void battle_stage_lights_start_from_record(s16* arg0);
extern void battle_stage_node_create_kind4(s16* arg0);
extern void battle_stage_node_create_kind5(s16* arg0);
extern void battle_effect_character_create(s16* arg0);

void battle_record_dispatch_key_pair(s16* arg0) {
    s16 first = arg0[0];
    s16 second = arg0[1];

    if (first >= 0) {
        switch ((second << 16) | first) {
        case 0:
            battle_stage_load_entry_records(arg0);
            break;
        case 1:
            battle_stage_lights_start_from_record(arg0);
            break;
        case 2:
            battle_stage_node_create_kind4(arg0);
            break;
        case 3:
            battle_stage_node_create_kind5(arg0);
            break;
        case 4:
            break;
        case 0x10000:
            battle_effect_character_create(arg0);
            break;
        }
    }
}
