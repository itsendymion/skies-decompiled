/* out = b - a for three floats. */
void battle_vector_subtract_second(float *arg0, float *arg1, float *arg2) {
    arg2[0] = arg1[0] - arg0[0];
    arg2[1] = arg1[1] - arg0[1];
    arg2[2] = arg1[2] - arg0[2];
}
