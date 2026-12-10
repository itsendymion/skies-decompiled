typedef unsigned char u8;

typedef struct Inner {
    u8 pad_00[0x3C];
    int value_3C;
} Inner;

typedef struct Player {
    u8 pad_00[0x24];
    Inner* inner_24;
} Player;

extern Player* battle_piece_tasks[];

int battle_slot_payload_pointer(unsigned int index) {
    Player* player = battle_piece_tasks[index];
    int result = 0;

    if (player != 0) {
        result = player->inner_24->value_3C;
    }
    return result;
}
