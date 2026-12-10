typedef signed short s16;

typedef struct ObjectState {
    s16 value_00;
    s16 value_02;
} ObjectState;

extern char battle_party_piece_model_format[];
extern void *battle_piece_tasks[];
extern void *battle_resource_registry;

extern int battle_cupil_model_index(s16 object_index);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void battle_registry_register_name(void *entries, const char *name, void *owner);

void battle_queue_party_piece_models(void) {
    char name[0x20];
    s16 index;

    for (index = 0; index < 4; index++) {
        if (battle_piece_tasks[index] != 0) {
            ObjectState *state =
                *(ObjectState **)((unsigned char *)battle_piece_tasks[index] + 0x24);

            if (state->value_02 == 2 && state->value_00 < 4) {
                s16 model_index = battle_cupil_model_index(index);

                if (model_index >= 15 && model_index < 26) {
                    fn_8025CB24(name, battle_party_piece_model_format, model_index);
                    battle_registry_register_name(battle_resource_registry, name, 0);
                }
            }
        }
    }
}
