typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleNinjaHasChunkTag2aNested {
    s16 tag_00;
} BattleNinjaHasChunkTag2aNested;

typedef struct BattleNinjaHasChunkTag2aLink {
    BattleNinjaHasChunkTag2aNested *nested_00;
} BattleNinjaHasChunkTag2aLink;

typedef struct BattleNinjaHasChunkTag2aObject {
    unsigned char pad_00[4];
    BattleNinjaHasChunkTag2aLink *link_04;
} BattleNinjaHasChunkTag2aObject;

extern s16 battle_ninja_count_texture_chunks(BattleNinjaHasChunkTag2aObject *object);

s32 battle_ninja_has_chunk_tag_2a(BattleNinjaHasChunkTag2aObject *object)
{
    if (object->link_04 != 0 && battle_ninja_count_texture_chunks(object) != 0) {
        switch ((u8)object->link_04->nested_00->tag_00) {
        case 0x2A:
            return 1;
        }
    }

    return 0;
}
