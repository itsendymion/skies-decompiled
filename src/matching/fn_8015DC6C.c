typedef unsigned int u32;
typedef unsigned char u8;

struct Struct8015DC6CInner {
    u32 flags;
    u8 unk4[0x198];
    float value;
};

struct Struct8015DC6C {
    u8 unk0[0x1D8];
    struct Struct8015DC6CInner *inner;
};

struct Struct8015DC6CArg {
    u8 unk0[0x1C];
    float value;
};

/*
 * Script command 0x2B (actor_message_table): sets state flag 0x80 and stores the
 * argument float at +0x19C.
 */
int script_cmd_set_flag80_value(struct Struct8015DC6C *self, struct Struct8015DC6CArg *arg) {
    struct Struct8015DC6CInner *inner = self->inner;
    int result = 0;

    inner->flags |= 0x80;
    inner->value = arg->value;
    return result;
}
