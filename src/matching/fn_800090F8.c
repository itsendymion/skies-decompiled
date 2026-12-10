typedef signed short s16;

extern void battle_stage_load_entry_records(s16* arg0);
extern void battle_stage_lights_start_from_record(s16* arg0);
extern void battle_stage_node_create_kind4(s16* arg0);
extern void battle_stage_node_create_kind5(s16* arg0);
extern void battle_character_create_object(s16* arg0);

/* Dispatches a packed record key to its handler. Returns 0 for
   unknown keys. */
int battle_record_dispatch_packed_key(int arg0, s16* arg1) {
    int ret = 1;

    switch (arg0) {
    case 0:
        battle_stage_load_entry_records(arg1);
        break;
    case 1:
        battle_stage_lights_start_from_record(arg1);
        break;
    case 2:
        battle_stage_node_create_kind4(arg1);
        break;
    case 3:
        battle_stage_node_create_kind5(arg1);
        break;
    /* Key 4 is accepted with no action. */
    case 4:
        break;
    case 0x10000:
        battle_character_create_object(arg1);
        break;
    default:
        ret = 0;
        break;
    }

    return ret;
}
