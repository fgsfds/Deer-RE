extern int interpolation_count;
extern int *interpolation_targets[];
extern int interpolation_previous[];
void set_interpolation(int *target);
#pragma aux set_interpolation parm [eax] modify exact [eax]
void set_interpolation(int *target)
{
    int count = interpolation_count;
    int i;
    if (count >= 2048)
        goto done;
    for (i = count - 1; i >= 0; --i)
        if (interpolation_targets[i] == target)
            goto done;
    interpolation_targets[count] = target;
    interpolation_previous[count++] = *target;
done:
    interpolation_count = count;
}
