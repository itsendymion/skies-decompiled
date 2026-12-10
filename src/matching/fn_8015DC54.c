typedef unsigned int u32;
typedef unsigned char u8;

struct Struct8015DC54Inner {
    u32 flags;
};

struct Struct8015DC54 {
    u8 unk0[0x1D8];
    struct Struct8015DC54Inner *inner;
};

/*
 * Script command 0x2C (actor_message_table): clears state flag 0x80.
 */
int script_cmd_clear_flag80(struct Struct8015DC54 *self) {
    struct Struct8015DC54Inner *inner = self->inner;
    int result = 0;

    inner->flags &= ~0x80;
    return result;
}
