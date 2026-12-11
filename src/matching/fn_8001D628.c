typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleGridCollectRectangleActorData {
    s8 kind_00;
    char pad_01[3];
    s8 leader_04;
} BattleGridCollectRectangleActorData;

typedef struct BattleGridCollectRectangleActorBody {
    char pad_00[0x1C];
    Vec3f position_1C;
    char pad_28[0x4C - 0x28];
    BattleGridCollectRectangleActorData *data_4C;
} BattleGridCollectRectangleActorBody;

typedef struct BattleGridCollectRectangleActor {
    char pad_00[0x24];
    BattleGridCollectRectangleActorBody *body_24;
} BattleGridCollectRectangleActor;

extern BattleGridCollectRectangleActor *battle_character_tasks[14];

extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern s8 battle_grid_character_at(Vec3f *position, s8 mode);
extern s32 battle_characters_on_opposite_sides(s8 kind, BattleGridCollectRectangleActor *actor);

static inline BattleGridCollectRectangleActor *FindActorByKind(s8 kind) {
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleGridCollectRectangleActor *entry = battle_character_tasks[index];

        if (entry != 0 && entry->body_24->data_4C->kind_00 == kind) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

s8 battle_grid_collect_rectangle(BattleGridCollectRectangleActor *actor, s16 *ids, s8 width, s8 height, Vec3f *origin, s8 mode) {
    BattleGridCollectRectangleActorData *data = actor->body_24->data_4C;
    Vec3f position;
    s8 count = 1;
    s8 found;
    s8 column;
    s8 row;
    s16 self;
    s8 slot;
    f32 start_x;
    s32 unique;

    if (origin == 0) {
        if (mode == 0) {
            BattleGridCollectRectangleActor *leader;
            self = data->leader_04;
            ids[0] = self;
            leader = FindActorByKind(actor->body_24->data_4C->leader_04);
            leader = leader != 0 ? leader : FindActorByKind(0);
            if (leader != 0) {
                battle_vector_copy(&leader->body_24->position_1C, &position);
            }
        } else {
            battle_vector_copy(&actor->body_24->position_1C, &position);
            self = data->kind_00;
            count = 0;
        }
    } else {
        self = data->kind_00;
        battle_vector_copy(origin, &position);
        count = 0;
    }

    start_x = position.x = position.x - 15.0f * (f32)(width / 2);
    position.z = position.z - 15.0f * (f32)(height / 2);
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            found = battle_grid_character_at(&position, 0);
            if (found >= 0) {
                if (found != self && found < 12 && battle_characters_on_opposite_sides(found, actor) != 0) {
                    unique = 1;
                    for (slot = 0; slot < count; slot++) {
                        if (found == ids[slot]) {
                            unique = 0;
                            break;
                        }
                    }
                    if (unique) {
                        ids[count] = found;
                        count++;
                    }
                }
            }
            position.x += 15.0f;
        }
        position.x = start_x;
        position.z += 15.0f;
    }
    ids[count] = -1;
    return count;
}
