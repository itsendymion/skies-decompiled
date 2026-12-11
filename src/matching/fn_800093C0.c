typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleResourceRegisterModelsOutput {
    int id;
    int unk4;
    u8 pad8[0x10];
    int sentinel;
} BattleResourceRegisterModelsOutput;

typedef struct BattleResourceRegisterModelsPayload {
    s16 first;
    u8 pad2[2];
    s16 second;
    u8 pad6[2];
    int id;
} BattleResourceRegisterModelsPayload;

typedef struct BattleResourceRegisterModelsDescriptor {
    s16 first;
    s16 kind;
    u8 pad4[8];
    BattleResourceRegisterModelsPayload* payload;
} BattleResourceRegisterModelsDescriptor;

extern int battle_kind_sub_match(s16 a, s16 b, s16 c, s16 d);
extern void* battle_resource_node_find_by_id(int identifier);

void battle_resource_register_models(
    BattleResourceRegisterModelsOutput* entries,
    s16 arg1,
    s16 arg2,
    BattleResourceRegisterModelsDescriptor* table
) {
    BattleResourceRegisterModelsDescriptor* descriptor;
    BattleResourceRegisterModelsOutput* current;
    s16 index = 0;
    s16 first;
    s16 kind;
    int is_special;
    int id;

    if (table == 0) {
        goto done;
    } else {
        descriptor = table;

    loop_top:
        first = descriptor->first;
        kind = descriptor->kind;
        if (first < 0) {
            goto done;
        }

        switch (kind) {
        case 3:
            goto kind_body;
        default:
            goto next_descriptor;
        }

    kind_body:
        {
            BattleResourceRegisterModelsPayload* payload;

            payload = descriptor->payload;
            if (payload->id == 0) {
                goto next_descriptor;
            }

            if (battle_kind_sub_match(arg1, arg2, payload->first, payload->second) == 0) {
                goto next_descriptor;
            }

            id = payload->id;
            switch (id / 100000) {
            case 99:
                is_special = 0;
                break;
            default:
                is_special = 1;
                break;
            }

            if (is_special != 0) {
                index = 0;
                if (battle_resource_node_find_by_id(id) == 0) {
                    goto scan_start;
                } else {
                    goto next_descriptor;
                }

                goto scan_check;

            scan_next:
                if (id == current->id) {
                    goto next_descriptor;
                }

                index++;
                current++;
                if (index >= 0x80) {
                    goto next_descriptor;
                }

            scan_check:
                if (current->id > 0) {
                    goto scan_next;
                }

                current = &entries[index];
                current->id = id;
                current->unk4 = 0;
                current->sentinel = -1;
                entries[index + 1].id = -1;
            } else {
                goto next_descriptor;
            }
        }

    next_descriptor:
        descriptor++;
        goto loop_top;
        goto done;

    done:
        return;
    }

scan_start:
    current = entries;
    goto scan_check;
}
