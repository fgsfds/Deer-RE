/* Restored from the original Deer RDH.EXE instructions; see docs/RDH.md. */
extern int hunt_request,hunt_request_value;
void set_hunt_request(int value) {
    hunt_request_value=value;
    hunt_request=1;
}
