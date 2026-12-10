typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn80083878Cell {
    u8 pad_00[0x0C];
    s8 x_0C;
    s8 y_0D;
} Fn80083878Cell;

typedef struct Fn80083878Object {
    u8 pad_00[0x24];
    Fn80083878Cell *payload_24;
} Fn80083878Object;

typedef struct Fn80083878Actor {
    u8 pad_00[0xAC];
    s8 width_AC;
    s8 height_AD;
} Fn80083878Actor;

typedef struct Fn80083878Result {
    u8 pad_00[0x04];
    s32 distance_04;
    s32 cost_08;
} Fn80083878Result;

extern Fn80083878Object *battle_piece_tasks[];

extern s32 __abs(s32 value);

void battle_piece_distance_and_cost(s32 unused, Fn80083878Result *result, s32 index, Fn80083878Actor *actor, s8 x, s8 y)
{
    s8 distance;
    s8 dx;
    s8 dy;
    s8 height;
    s16 width;
    s8 best;
    s32 half;

    width = actor->width_AC;
    height = actor->height_AD;
    dx = __abs(battle_piece_tasks[index]->payload_24->x_0C - x);
    while (--width > 0) {
        distance = __abs(width + battle_piece_tasks[index]->payload_24->x_0C - x);
        dx = (dx > distance) ? dx : distance;
    }
    dy = __abs(battle_piece_tasks[index]->payload_24->y_0D - y);
    while (--height > 0) {
        distance = __abs(battle_piece_tasks[index]->payload_24->y_0D - y);
        dy = (dy > distance) ? dy : distance;
    }
    best = (dy > dx) ? dy : dx;
    result->distance_04 = best;
    if (dy > dx) {
        half = dx / 2;
    } else {
        half = dy / 2;
    }
    best += half;
    result->cost_08 = best;
}
