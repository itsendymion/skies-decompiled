typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptedSceneExitTaskTask {
    char pad_00[0x19];
    u8 state_19;
    char pad_1A[0x0A];
    void *object_24;
} ScriptedSceneExitTaskTask;

typedef struct ScriptedSceneExitTaskControllerRow {
    char pad_00[0x08];
    u32 flags_08;
} ScriptedSceneExitTaskControllerRow;

extern ScriptedSceneExitTaskControllerRow *pad_record_table[];
extern s32 scene_exit_fade_frames;
extern s32 fade_wipe_drawing;
extern void *player_actor;
extern const f32 lbl_80349818;

extern void actor_script_state_create(ScriptedSceneExitTaskTask *task);
extern s32 script_actor_step(void *object);
extern void controller_choose_active_pad(void);
extern s32 disc_error_read_latch(void);
extern void fade_start_to_black(f32 value);
extern void audio_stream_stop_request(s32 value);
extern void audio_manager_stream_shutdown(void);
extern void field_mode_request_leave_flagged(void);
extern void actor_script_state_free(void *object);
extern void route_task_release(ScriptedSceneExitTaskTask *task);

void scripted_scene_exit_task(ScriptedSceneExitTaskTask *task)
{
    void *object = task->object_24;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        actor_script_state_create(task);
        scene_exit_fade_frames = 0;
        task->state_19 = 1;
    case 1:
        if (script_actor_step(object) == 0) {
            controller_choose_active_pad();
            if ((pad_record_table[0]->flags_08 & 0x100) || (pad_record_table[0]->flags_08 & 0x1000) || disc_error_read_latch() != 0) {
                fade_start_to_black(lbl_80349818);
                audio_stream_stop_request(10);
                task->state_19 = 2;
                fade_wipe_drawing = 0;
            }
        }
        break;
    case 2:
        if (scene_exit_fade_frames > 12) {
            audio_manager_stream_shutdown();
            player_actor = 0;
            field_mode_request_leave_flagged();
        } else {
            scene_exit_fade_frames++;
        }
        break;
    case 3:
    case 0xFF:
        actor_script_state_free(object);
        route_task_release(task);
        break;
    }
}
