// Instruction-free identities constrain the observed count and bound registers.
int bound_in_edx(int value);
#pragma aux bound_in_edx = parm [edx] value [edx] modify exact [];
int count_in_ecx(int value);
#pragma aux count_in_ecx = parm [ecx] value [ecx] modify exact [];
extern int interpolation_count;
extern volatile int interpolation_fixed_count;
extern int *interpolation_targets[];
extern int interpolation_previous[], interpolation_saved[];
void stop_interpolation(int *target);
#pragma aux stop_interpolation parm [eax] modify exact [eax]
void stop_interpolation(int *target)
{
    int count = count_in_ecx(interpolation_count);
    int i = count - 1;
    int lower;
    if (i >= bound_in_edx(interpolation_fixed_count)) {
        lower = interpolation_fixed_count;
        do {
            if (interpolation_targets[i] == target) {
                interpolation_previous[i] = interpolation_previous[count - 1];
                interpolation_saved[i] = interpolation_saved[count - 1];
                --count;
                interpolation_targets[i] = interpolation_targets[count];
            }
            --i;
        } while (i >= lower);
    }
    interpolation_count = count;
}
