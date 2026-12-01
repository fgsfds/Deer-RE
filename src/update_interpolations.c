extern int interpolation_count;
extern int *interpolation_targets[];
extern int interpolation_previous[];
void update_interpolations(void)
{
    int i;
    for (i = interpolation_count - 1; i >= 0; --i)
        interpolation_previous[i] = *interpolation_targets[i];
}
