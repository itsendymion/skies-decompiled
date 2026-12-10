extern const float lbl_8034A35C;
extern const float lbl_8034A360;
extern const float lbl_8034A364;
extern const float lbl_8034A368;

/* Initialises an animation config block (output +0x6C): base record 0's
   first byte, four floats and the blend scale (+0xC0) used by ship_animation_transition_handoff. */
int ship_animation_config_init(void* object) {
    unsigned char* state = object;
    state[0] = 0;
    *(float*)(state + 0xB0) = lbl_8034A35C;
    *(float*)(state + 0xB4) = lbl_8034A360;
    *(float*)(state + 0xBC) = lbl_8034A364;
    *(float*)(state + 0xC0) = lbl_8034A368; /* blend scale 1.0 */
    *(float*)(state + 0xC4) = lbl_8034A368;
    return 1;
}
