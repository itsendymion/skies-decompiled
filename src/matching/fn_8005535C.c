typedef signed char s8;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct SourceState {
    s8 kind_00;
} SourceState;

typedef struct SourceOwner {
    char pad_00[0x4C];
    SourceState* state_4C;
} SourceOwner;

typedef struct SourceObject {
    char pad_00[0x24];
    SourceOwner* owner_24;
} SourceObject;

extern const float lbl_80348748;

extern void battle_character_scaled_position(Vec3f* current, int kind, SourceObject* source,
                        float value, float scale);
extern void battle_character_last_node_position(SourceObject* source, Vec3f* previous);

void battle_camera_capture_current_and_previous(Vec3f* current, Vec3f* previous, SourceObject* source,
                 float value)
{
    battle_character_scaled_position(current, source->owner_24->state_4C->kind_00, source, value,
                lbl_80348748);
    battle_character_last_node_position(source, previous);
}
