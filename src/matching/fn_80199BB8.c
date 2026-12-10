/* Stores a float pair at record +0x0C/+0x10 (node payload +0x14/+0x18
 * when the record is payload + 8).
 */
void panel_record_set_target(float *arg0, float arg1, float arg2) {
    arg0[3] = arg1;
    arg0[4] = arg2;
}
