typedef struct {
    unsigned char pad[0x2C];
    float field_2C;
    unsigned char pad_30[0x74];
} Unk80116028Entry;

extern Unk80116028Entry player_variant_records[];

extern int player_variant_index(void);

/* Return the float at +0x2C of the current player-variant entry (player_variant_records). */
float player_variant_camera_value(void) {
    return player_variant_records[player_variant_index()].field_2C;
}
