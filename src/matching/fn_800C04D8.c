typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* One input keyframe: nine 32-bit words of the parameter block. */
typedef struct KeyInput {
    Vec3 position;
    f32 extra0;
    f32 extra1;
    s32 angle0;
    s32 angle1;
    s32 angle2;
    s32 duration;
} KeyInput;

#define KEY_FIRST_WORD 27
#define KEY_WORDS 9
#define KEY_MAX 8

/* Effect parameter block, addressed as named header fields or as raw words. */
typedef union Parameters {
    s32 words[KEY_FIRST_WORD + KEY_MAX * KEY_WORDS];
    struct {
        u8 unknown_00[0x48];
        u32 kind;
        u32 unknown_4C;
        u32 loop;
        u8 unknown_54[0x14];
        s32 count;
    } header;
} Parameters;

typedef struct FullParameters {
    u32 type;
    Parameters body;
} FullParameters;

typedef struct Context {
    u8 unknown_00[0x10];
    FullParameters *parameters;
} Context;

typedef struct Angles {
    u8 unused;
    u8 x;
    u8 y;
    u8 z;
} Angles;

typedef struct Resource {
    u8 kind;
    u8 unknown_01;
    u8 count;
    u8 unknown_03;
    s32 reverse;
    s32 durations[KEY_MAX + 1];
    u32 total;
    Vec3 positions[KEY_MAX + 1];
    u8 unknown_9C[0xD8];
    f32 extra0[KEY_MAX + 1];
    f32 extra1[KEY_MAX + 1];
    Angles angles[KEY_MAX + 1];
} Resource;

typedef struct Owner {
    u8 unknown_000[0x1C8];
    Context *context;
    u8 unknown_1CC[0x90];
    Resource *resource;
} Owner;

typedef struct Selector {
    u32 header;
    u32 enabled;
    Vec3 position;
    f32 extra0;
    f32 extra1;
    Vec3 rotation;
} Selector;

extern Selector scene_lights[];
extern const char light_track_resource_build_message[];
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void debug_print_compiled_out(const char *format, ...);
extern u8 unit_float_to_alpha(f32 value);

#define KEY_AT(parameters, i) \
    ((KeyInput *)&(parameters)->words[KEY_FIRST_WORD + (i) * KEY_WORDS])

void light_track_resource_build(Owner *owner) {
    s32 count;
    Parameters *parameters;
    u32 total;
    Resource *resource;

    total = 0;
    parameters = &owner->context->parameters->body;
    count = parameters->header.count;
    resource = arena_allocate_counted_list0(1, sizeof(Resource));
    if (resource == 0) {
        debug_print_compiled_out(light_track_resource_build_message);
    }
    if (count <= 0) {
        count = -count;
        resource->reverse = 1;
    } else {
        resource->reverse = 0;
    }
    if (count > KEY_MAX) {
        count = KEY_MAX;
    }
    resource->kind = parameters->header.kind > 5 ? 0 : parameters->header.kind;
    resource->count = count;
    resource->unknown_03 = 0;

    switch (resource->kind) {
    case 0: {
        s32 i;
        KeyInput *key;

        resource->count++;
        resource->angles[0].x = unit_float_to_alpha(scene_lights[7].rotation.x);
        resource->angles[0].y = unit_float_to_alpha(scene_lights[7].rotation.y);
        resource->angles[0].z = unit_float_to_alpha(scene_lights[7].rotation.z);
        for (i = 0; i < resource->count - 1; i++) {
            key = KEY_AT(parameters, i);
            resource->angles[i + 1].x = key->angle0;
            resource->angles[i + 1].y = key->angle1;
            resource->angles[i + 1].z = key->angle2;
            resource->durations[i] = key->duration;
            if (resource->durations[i] == 0) {
                resource->durations[i] = 1;
            }
            total += resource->durations[i];
        }
        break;
    }
    case 1: {
        s32 i;
        KeyInput *key;

        resource->count++;
        resource->positions[0].x = scene_lights[8].position.x;
        resource->positions[0].y = scene_lights[8].position.y;
        resource->positions[0].z = scene_lights[8].position.z;
        resource->angles[0].x = unit_float_to_alpha(scene_lights[8].rotation.x);
        resource->angles[0].y = unit_float_to_alpha(scene_lights[8].rotation.y);
        resource->angles[0].z = unit_float_to_alpha(scene_lights[8].rotation.z);
        for (i = 0; i < resource->count - 1; i++) {
            key = KEY_AT(parameters, i);
            resource->positions[i + 1].x = key->position.x;
            resource->positions[i + 1].y = key->position.y;
            resource->positions[i + 1].z = key->position.z;
            resource->angles[i + 1].x = key->angle0;
            resource->angles[i + 1].y = key->angle1;
            resource->angles[i + 1].z = key->angle2;
            resource->durations[i] = key->duration;
            if (resource->durations[i] == 0) {
                resource->durations[i] = 1;
            }
            total += resource->durations[i];
        }
        break;
    }
    case 5: {
        s32 i;
        KeyInput *key;

        resource->count++;
        resource->positions[0].x = scene_lights[1].position.x;
        resource->positions[0].y = scene_lights[1].position.y;
        resource->positions[0].z = scene_lights[1].position.z;
        resource->angles[0].x = unit_float_to_alpha(scene_lights[1].rotation.x);
        resource->angles[0].y = unit_float_to_alpha(scene_lights[1].rotation.y);
        resource->angles[0].z = unit_float_to_alpha(scene_lights[1].rotation.z);
        resource->extra0[0] = scene_lights[1].extra0;
        resource->extra1[0] = scene_lights[1].extra1;
        for (i = 0; i < resource->count - 1; i++) {
            key = KEY_AT(parameters, i);
            resource->positions[i + 1].x = key->position.x;
            resource->positions[i + 1].y = key->position.y;
            resource->positions[i + 1].z = key->position.z;
            resource->angles[i + 1].x = key->angle0;
            resource->angles[i + 1].y = key->angle1;
            resource->angles[i + 1].z = key->angle2;
            resource->durations[i] = key->duration;
            if (resource->durations[i] == 0) {
                resource->durations[i] = 1;
            }
            resource->extra0[i + 1] = key->extra0;
            resource->extra1[i + 1] = key->extra1;
            total += resource->durations[i];
        }
        break;
    }
    default: {
        s32 i;
        s32 selector;
        KeyInput *key;

        resource->count++;
        selector = resource->kind - 2;
        resource->positions[0].x = scene_lights[9 + selector].position.x;
        resource->positions[0].y = scene_lights[9 + selector].position.y;
        resource->positions[0].z = scene_lights[9 + selector].position.z;
        resource->angles[0].x = unit_float_to_alpha(scene_lights[9 + selector].rotation.x);
        resource->angles[0].y = unit_float_to_alpha(scene_lights[9 + selector].rotation.y);
        resource->angles[0].z = unit_float_to_alpha(scene_lights[9 + selector].rotation.z);
        resource->extra0[0] = scene_lights[9 + selector].extra0;
        resource->extra1[0] = scene_lights[9 + selector].extra1;
        for (i = 0; i < resource->count - 1; i++) {
            key = KEY_AT(parameters, i);
            resource->positions[i + 1].x = key->position.x;
            resource->positions[i + 1].y = key->position.y;
            resource->positions[i + 1].z = key->position.z;
            resource->angles[i + 1].x = key->angle0;
            resource->angles[i + 1].y = key->angle1;
            resource->angles[i + 1].z = key->angle2;
            resource->durations[i] = key->duration;
            if (resource->durations[i] == 0) {
                resource->durations[i] = 1;
            }
            resource->extra0[i + 1] = key->extra0;
            resource->extra1[i + 1] = key->extra1;
            total += resource->durations[i];
        }
        break;
    }
    }

    resource->durations[resource->count - 1] = resource->durations[0];
    if (parameters->header.loop != 0 || resource->kind <= 1 || resource->kind >= 5) {
        total += resource->durations[0];
    }
    resource->total = total;
    owner->resource = resource;
}
