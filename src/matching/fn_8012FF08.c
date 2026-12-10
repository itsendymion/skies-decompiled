typedef signed int s32;
typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8012FF08Payload {
    u8 pad0;
    u8 kind;
} Fn8012FF08Payload;

typedef struct Fn8012FF08State {
    u8 pad0[0x24];
    Fn8012FF08Payload *payload;
} Fn8012FF08State;

extern Fn8012FF08State *ship_rank_panel;

/* Returns 1 while the ship_rank_panel panel's mode byte (payload +1) is
 * 13, 14, 15 or 16. */
s32 ship_rank_panel_in_modes_13_16(void) {
    u32 kind = ship_rank_panel->payload->kind;
    s32 signed_kind = (s8)kind;

    if (signed_kind == 13) {
        goto matched;
    }

    /* 14 or 15. */
    if ((u8)(kind - 14) <= 1) {
        goto matched;
    }

    if (signed_kind == 16) {
        goto matched;
    }

    goto failed;

matched:
    return 1;

failed:
    return 0;
}
