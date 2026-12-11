typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShipGunDisplayPostSoundInner {
    u8 pad_000[0x38];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    u8 pad_044[0x1A8];
    u8 enabled_1EC;
    u8 index_1ED;
    u8 enabled_1EE;
    u8 clear_1EF;
    u8 value_1F0;
    u8 value_1F1;
    u8 pad_1F2[0x3A];
    s16 value_22C;
    s16 value_22E;
} ShipGunDisplayPostSoundInner;

typedef struct ShipGunDisplayPostSoundOwner {
    u8 pad_00[0x24];
    ShipGunDisplayPostSoundInner *inner;
} ShipGunDisplayPostSoundOwner;

typedef struct ShipGunDisplayPostSoundSelf {
    s32 value_00;
    u8 pad_04[4];
    s32 index_08;
    u8 pad_0C[0x1C];
    ShipGunDisplayPostSoundOwner *owner_28;
    s32 active_2C;
    u8 pad_30[4];
    s32 value_34;
    u8 pad_38[0x10];
    s32 value_48;
    u8 pad_4C[4];
    s32 value_50;
    u8 pad_54[0x14];
    void *counters_68;
} ShipGunDisplayPostSoundSelf;

void ship_gun_display_post_sound(ShipGunDisplayPostSoundSelf *self, f32 x, f32 y, f32 z)
{
    u8 *counter;
    s32 offset;
    s32 count;

    if (self->active_2C == 0) {
        return;
    }

    self->owner_28->inner->position_x = x;
    self->owner_28->inner->position_y = y;
    self->owner_28->inner->position_z = z;
    self->owner_28->inner->enabled_1EC = 1;
    self->owner_28->inner->index_1ED = self->index_08;
    self->owner_28->inner->enabled_1EE = 1;
    self->owner_28->inner->clear_1EF = 0;
    self->owner_28->inner->value_1F0 = self->value_48;
    self->owner_28->inner->value_1F1 = self->value_00;
    self->owner_28->inner->value_22C = self->value_34;
    self->owner_28->inner->value_22E = self->value_50;

    offset = self->index_08 * 0x1C;
    counter = (u8 *)self->counters_68 + offset;
    count = *(s32 *)(counter + 0x2C);
    *(s32 *)(counter + 0x2C) = count + 1;
}
