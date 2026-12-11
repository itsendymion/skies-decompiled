typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SceneLightSetDefaultsBody {
    f32 x0;
    f32 y0;
    f32 z0;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;
} SceneLightSetDefaultsBody;

typedef struct SceneLightSetDefaultsRecord {
    u32 header;
    u32 enabled;
    SceneLightSetDefaultsBody body;
} SceneLightSetDefaultsRecord;

extern SceneLightSetDefaultsRecord scene_lights[12];
extern s32 scene_light_save_depth;

extern void light_bank1_set_second_word(s32 mode);
extern void light_bank2_set_second_word(s32 mode);
extern void scene_light_give_all(void);

void scene_light_set_defaults(void)
{
    SceneLightSetDefaultsRecord *records = scene_lights;

    scene_light_save_depth = 0;
    records[0].body.x0 = 1.0f;
    records[0].body.y0 = 1.0f;
    records[0].body.z0 = 1.0f;
    records[0].body.x1 = 1.0f;
    records[0].body.y1 = 0.4f;
    records[0].body.y2 = 1.0f;
    records[0].body.x2 = 1.0f;
    records[0].body.z1 = 1.0f;
    records[2].body.x0 = 0.0f;
    records[2].body.y0 = 0.0f;
    records[2].body.z0 = 0.0f;
    records[2].body.x1 = 0.0f;
    records[2].body.y1 = 0.0f;
    records[2].body.y2 = 0.4f;
    records[2].body.x2 = 0.4f;
    records[2].body.z1 = 0.4f;
    records[0].enabled = 1;
    records[1] = records[0];
    records[2].enabled = 1;
    records[7] = records[2];
    records[3].body.x0 = 1.0f;
    records[3].body.y0 = -1.0f;
    records[3].body.z0 = 1.0f;
    records[3].body.x1 = 0.0f;
    records[3].body.y1 = 0.0f;
    records[3].body.y2 = 1.0f;
    records[3].body.x2 = 1.0f;
    records[3].body.z1 = 1.0f;
    records[4].body.x0 = 0.0f;
    records[4].body.y0 = 0.0f;
    records[4].body.z0 = 0.0f;
    records[4].body.x1 = 2.0f;
    records[4].body.y1 = 10.0f;
    records[4].body.y2 = 1.0f;
    records[4].body.x2 = 1.0f;
    records[4].body.z1 = 1.0f;
    records[3].enabled = 1;
    records[8] = records[3];
    records[4].enabled = 0;
    records[5] = records[4];
    records[6] = records[4];
    records[9] = records[4];
    records[10] = records[4];
    records[11] = records[4];
    light_bank1_set_second_word(4);
    light_bank2_set_second_word(4);
    scene_light_give_all();
}
