typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BoundSfxSlotsServiceData {
    u32 handle_00;
    char pad_04[0x08];
    u8 kind_0C;
    u8 variant_0D;
    char pad_0E[0x01];
    u8 mode_0F;
} BoundSfxSlotsServiceData;

typedef struct BoundSfxSlotsServiceObject {
    char pad_00[0x18];
    u8 flags_18;
    u8 timer_19;
    char pad_1A[0x0A];
    BoundSfxSlotsServiceData *data_24;
} BoundSfxSlotsServiceObject;

typedef struct BoundSfxSlotsServiceSlot {
    BoundSfxSlotsServiceObject *object_00;
    s32 state_04;
} BoundSfxSlotsServiceSlot;

extern BoundSfxSlotsServiceSlot sfx_slot_table[3];

extern s32 sound_handle_is_playing(u32 handle);
extern u32 sound_effect_play(s32 priority, s32 kind, s32 variant);
extern void sound_handle_set_volume(u32 handle, s32 mode);

/* Retail keeps r3 out of every scratch web from entry through the loop header
 * (`lis r4` base temp, `lwz r4, 0(r31)` slot object; unique in the DOL): the
 * definition returns int yet has no return statement, so CodeWarrior treats
 * the undefined return register as live. Callers ignore the value. */
s32 bound_sfx_slots_service(void)
{
    s32 i;
    BoundSfxSlotsServiceObject *object;
    BoundSfxSlotsServiceData *data;

    for (i = 0; i < 3; i++) {
        object = sfx_slot_table[i].object_00;
        if (object == 0) {
            continue;
        }
        if (object->flags_18 & 0x40) {
            sfx_slot_table[i].object_00 = 0;
            sfx_slot_table[i].state_04 = 0;
            continue;
        }
        data = object->data_24;
        switch (sfx_slot_table[i].state_04) {
        case 1:
            if (sound_handle_is_playing(data->handle_00) == 0 || data->handle_00 <= 2) {
                data->handle_00 = sound_effect_play(-1, data->kind_0C, data->variant_0D);
                sfx_slot_table[i].object_00->timer_19 = 10;
            }
            sound_handle_set_volume(data->handle_00, data->mode_0F);
            sfx_slot_table[i].state_04 = 2;
            break;
        case 2:
            sound_handle_set_volume(data->handle_00, data->mode_0F);
            break;
        case 3:
        default:
            break;
        }
    }
}
