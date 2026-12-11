typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleRumbleRefreshAvailabilityState {
    u8 pad_000[0x6C];
    u32 flags;
    u8 pad_070[0xF8];
    u32 resource;
    u8 active;
    u8 record_value;
    u8 adjustment;
    u8 minimum;
    u8 maximum;
} BattleRumbleRefreshAvailabilityState;

extern BattleRumbleRefreshAvailabilityState battle_state;
extern int rumble_channel_available(int index);

void battle_rumble_refresh_availability(void) {
    if (rumble_channel_available(0)) {
        battle_state.flags |= 0x100000;
        battle_state.resource = 0;
    } else {
        battle_state.flags &= ~0x100000;
    }
}
