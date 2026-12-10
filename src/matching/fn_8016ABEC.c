extern void sailing_panel_request_close(void);
extern void camera_angle_panel_request_close(void);
extern void altitude_panel_request_close(void);
extern void resource_slots_release_models(void);

void sailing_panels_close_all(void) {
    sailing_panel_request_close();
    camera_angle_panel_request_close();
    altitude_panel_request_close();
    resource_slots_release_models();
}
