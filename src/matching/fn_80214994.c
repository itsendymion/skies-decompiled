typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ScriptOpShipRouteWarpStartState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ScriptOpShipRouteWarpStartState;

extern void ship_route_warp_start(u8 *cursor);

int script_op_ship_route_warp_start(u32 message, ScriptOpShipRouteWarpStartState *state) {
    u8 *cursor;
    u8 *payload;
    u32 offset;

    /* Bit 0 of the message word is the parse message. */
    if (message & 1) {
        cursor = state->cursor_1C;
        payload = cursor + 4;
        offset = *(u32 *)(cursor + 4);
        state->cursor_1C = payload + 4;
        ship_route_warp_start(payload + offset);
        return 0;
    }
    return 1;
}
