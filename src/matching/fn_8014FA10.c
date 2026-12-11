typedef signed short s16;
typedef signed int s32;

typedef struct ShipRecordResetLeaf {
    char pad_00[0x28];
    s32 value_28;
    char pad_2C[0x18];
    s32 value_44;
    char pad_48[0x18];
    s32 value_60;
    char pad_64[0x18];
    s32 value_7C;
} ShipRecordResetLeaf;

typedef struct ShipRecordResetContainer {
    char pad_00[0x24];
    struct ShipRecordResetOwner *owner_24;
} ShipRecordResetContainer;

typedef struct ShipRecordResetOwner {
    char pad_00[0x1E4];
    ShipRecordResetLeaf *leaf_1E4;
} ShipRecordResetOwner;

typedef struct ShipRecordResetResource {
    char pad_00[0x10];
    ShipRecordResetContainer *container_10;
} ShipRecordResetResource;

typedef struct ShipRecordResetSelf {
    char pad_00[0x08];
    ShipRecordResetResource *resource_08;
    char pad_0C[0x0C];
    s32 value_18;
    s32 value_1C;
    s16 value_20;
    s16 value_22;
    char pad_24[0x02];
    s16 value_26;
    s32 value_28;
    char pad_2C[0x0C];
    s16 value_38;
    s16 value_3A;
    s16 value_3C;
    s16 value_3E;
    char pad_40[0x04];
    s32 value_44;
    char pad_48[0x98];
    s16 value_E0;
    s16 value_E2;
    s16 value_E4;
    s16 value_E6;
    char pad_E8[0xA0];
    s16 value_188;
    s16 value_18A;
    s16 value_18C;
    s16 value_18E;
    char pad_190[0x04];
    s32 value_194;
    char pad_198[0x98];
    s16 value_230;
    s16 value_232;
    s16 value_234;
    s16 value_236;
    char pad_238[0x04];
    s32 value_23C;
    char pad_240[0x98];
    s32 value_2D8;
    char value_2DC[0x680];
    char pad_95C[0x4C];
    s32 value_9A8;
    s32 value_9AC;
    s32 value_9B0;
    s32 value_9B4;
    s32 value_9B8;
    s32 value_9BC;
    char pad_9C0[0x30];
    s32 value_9F0;
} ShipRecordResetSelf;

extern s32 ship_round_counter;
extern s32 ship_side_status_bits(ShipRecordResetSelf *self, s32 index);
extern void *memset(void *destination, int value, unsigned long size);

void ship_record_reset(ShipRecordResetSelf *self) {
    ShipRecordResetSelf *record;
    s32 i;

    self->value_20 = 0;
    record = self;
    self->value_18 = 0;
    self->value_1C = 0;
    self->value_22 = 0;
    self->value_3E = 0;
    self->value_3C = 0;
    self->value_3A = 0;
    self->value_38 = ship_round_counter;
    self->value_E6 = 0;
    self->value_E4 = 0;
    self->value_E2 = 0;
    self->value_E0 = ship_round_counter;
    self->value_18E = 0;
    self->value_18C = 0;
    self->value_18A = 0;
    self->value_188 = ship_round_counter;
    self->value_236 = 0;
    self->value_234 = 0;
    self->value_232 = 0;
    self->value_230 = ship_round_counter;
    self->value_194 = 0;
    self->value_23C = 0;

    for (i = 0; i < 2; i++) {
        record->value_44 = ship_side_status_bits(self, i);
        record = (ShipRecordResetSelf *)((char *)record + 0xA8);
    }

    memset((char *)self + 0x2DC, 0, 0x680);
    self->value_9A8 = 0;
    self->value_9AC = 0;
    self->value_9B0 = 0;
    self->value_9B4 = -1;
    self->value_9B8 = 0;
    self->value_9BC = 0;
    self->value_2D8 = 0;
    self->value_26 = 0;
    self->value_28 = -1;

    if (self != 0 && self->resource_08 != 0 &&
        self->resource_08->container_10 != 0) {
        ShipRecordResetLeaf *leaf =
            self->resource_08->container_10->owner_24->leaf_1E4;

        leaf->value_28 = 0;
        leaf->value_44 = 0;
        leaf->value_60 = 0;
        leaf->value_7C = 0;
    }

    self->value_9F0 = 1;
}
