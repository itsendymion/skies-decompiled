typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MasterFader {
    float volume;
    float target;
    float start;
    float time;
    float deltaTime;
    float pauseVolume;
    float pauseTarget;
    float pauseStart;
    float pauseTime;
    float pauseDeltaTime;
    u32 sequenceId;
    u8 sequenceMode;
    u8 type;
} MasterFader;

extern MasterFader lbl_8032B59C[32];
extern u32 lbl_80347CA8;

int fn_8026D488(u8 volumeGroup)
{
    if (lbl_8032B59C[volumeGroup].type != 4 &&
        (lbl_80347CA8 & (1 << volumeGroup)) != 0 &&
        lbl_8032B59C[volumeGroup].start > lbl_8032B59C[volumeGroup].target) {
        return 1;
    }
    return 0;
}
