#include "push_swap.h"

void    init_state(t_state *state)
{
    state->to_resolve_with = ADAPTIVE;
    state->requested = ADAPTIVE;
    state->disorder = 0.0;
    state->benchmark = FALSE;
}

t_bool    push_swap(int argc, char **argv)
{
    t_state    state;
    t_data    d;
    int        *values;
    ssize_t    count;

    init_state(&state);
    values = malloc((size_t) count_numbers(argv, argc) * sizeof(int));
    if (!values)
        error_exit();
    count = parse_args(argc, argv, &state, values);
    if (count == -1)
        return free(values) , FALSE;
    if (!init_stack(&d, values, count))
        return free(values) , FALSE;
    free(values);
    sort_stack(&d, &state);
    if (state.benchmark == TRUE)
        print_bench(&d, &state);
    free_stack(&d);
    return TRUE;
}

int    main(int argc, char **argv)
{
    if (argc < 2)
        return (0);

    t_bool ret = push_swap(argc, argv);

    if (ret == FALSE) 
        error_exit();
    return 0;
}