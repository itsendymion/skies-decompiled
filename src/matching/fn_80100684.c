typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RouteWarpMenuState {
    s32 previous_route_id_00;
    s32 route_id_04;
    u8 route_letter_08;
    u8 pad_09[0xB];
} RouteWarpMenuState;

extern RouteWarpMenuState party_route;

extern void* arena_find_or_allocate_stage_block(u32 route_id, u32 route_letter, u32 entry_id, u32 size);

/* Gets or allocates a keyed resource block for the current stage
   (route id and letter from party_route). */
void* stage_block_find_or_allocate(u32 entry_id, u32 size) {
    return arena_find_or_allocate_stage_block((u16)party_route.route_id_04, party_route.route_letter_08, entry_id, size);
}
