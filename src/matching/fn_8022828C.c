/*
 * Sets the InterpState floats: value, velocity, +0x0C, target, duration,
 * damping. The enabled word (+0x00) is left unchanged.
 */
void spring_value_set_numbers(float *arg0, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6) {
    arg0[1] = arg1;
    arg0[2] = arg2;
    arg0[3] = arg3;
    arg0[4] = arg4;
    arg0[5] = arg5;
    arg0[6] = arg6;
}
