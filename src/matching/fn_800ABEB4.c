typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct EffectOwnerResetSpawnDescriptor {
    u8 pad_00[0x2C];
    float value_2c;
    float value_30;
    float value_34;
    u32 value_38;
    u32 value_3c;
    u32 value_40;
    u32 mode_44;
} EffectOwnerResetSpawnDescriptor;

typedef struct EffectOwnerResetSpawnMid {
    u8 pad_00[0x10];
    EffectOwnerResetSpawnDescriptor *desc_10;
} EffectOwnerResetSpawnMid;

typedef struct EffectOwnerResetSpawnSelf {
    u8 pad_000[0xB4];
    float value_b4;
    float value_b8;
    float value_bc;
    u32 value_c0;
    u32 value_c4;
    u32 value_c8;
    u8 pad_0cc[0x18];
    void *field_e4;
    u8 pad_0e8[0x84];
    u16 field_16c;
    u8 pad_16e[0x5A];
    EffectOwnerResetSpawnMid *mid_1c8;
    u8 pad_1cc[0x2E];
    u8 field_1fa;
    u8 field_1fb;
    u16 field_1fc;
    u8 pad_1fe[0x1E];
    u8 field_21c;
    u8 pad_21d[0x15];
    u16 field_232;
    u8 pad_234[0x2];
    u16 field_236;
    u8 pad_238[0x24];
    void *field_25c;
    u8 pad_260[0x4];
    void *field_264;
} EffectOwnerResetSpawnSelf;

extern void *slot_list_allocate(int count);
extern void *model_chunk_skip_known_header(void *arg0);
extern void *model_uv_table_build(void *arg0);

/* Resets an effect owner's spawn state: counters, offset position/angles from
 * the descriptor (mode 1 = attached), an 8-slot child list and the record
 * block at +0x25C. */
void effect_owner_reset_spawn(EffectOwnerResetSpawnSelf *self) {
    self->field_1fb = 0;
    self->field_1fa = 1;
    self->field_232 = 0;
    self->field_21c = 0;

    if (self->mid_1c8->desc_10->mode_44 == 1) {
        self->value_b4 = self->mid_1c8->desc_10->value_2c;
        self->value_b8 = self->mid_1c8->desc_10->value_30;
        self->value_bc = self->mid_1c8->desc_10->value_34;
        self->value_c0 = self->mid_1c8->desc_10->value_38;
        self->value_c4 = self->mid_1c8->desc_10->value_3c;
        self->value_c8 = self->mid_1c8->desc_10->value_40;
        self->field_16c = 1;
    } else {
        self->value_bc = 0.0f;
        self->value_b8 = 0.0f;
        self->value_b4 = 0.0f;
        self->value_c8 = 0;
        self->value_c4 = 0;
        self->value_c0 = 0;
        self->field_16c = 0;
    }

    self->field_1fc = 0;
    self->field_236 = 8;

    if (self->field_264 == 0) {
        self->field_264 = slot_list_allocate(self->field_236);
    }

    if (self->field_e4 != 0 && self->field_25c == 0) {
        self->field_25c = model_uv_table_build(model_chunk_skip_known_header(self->field_e4));
    }
}
