extern void field_object_release_model(void* object);

/* "hasigo3" handler (lbl_802E2888): teardown only, when the state byte (+0x19) is 0xFF. */
void hasigo3_handler_task(void* object) {
    if (((unsigned char*)object)[0x19] == 0xFF) {
        field_object_release_model(object);
    }
}
