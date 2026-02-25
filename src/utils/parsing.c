#include "utils/parsing.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum matrix_type parse_type(const char *arg)
{
    if (!strcmp("row", arg))
        return TYPE_ROW_PTR;
    if (!strcmp("blk", arg))
        return TYPE_CON_BLK;
    if (!strcmp("spa", arg))
        return TYPE_SPA_MAT;
    if (!strcmp("csr", arg))
        return TYPE_CSR_MAT;
    if (!strcmp("all", arg))
        return TYPE_ALL_MAT;

    fprintf(stderr, "Invalid matrix type");
    return TYPE_INVALID;
}

size_t atosize_t(char *arg)
{
    char *endptr = NULL;
    errno = 0;
    size_t val = strtoumax(arg, &endptr, 10);
    if (errno == ERANGE)
        return fprintf(stderr, "Value out of size_t range"), 0;

    if (endptr == arg || *endptr != '\0')
        return fprintf(stderr, "Invalid characters in input\n"), 0;

    if (val > SIZE_MAX)
        return fprintf(stderr, "Value too large for size_t\n"), 0;

    return val;
}

int parse_range(char *arg, size_t *start, size_t *end)
{
    char *colon = strchr(arg, ':');
    if (!colon)
    {
        size_t val = atosize_t(arg);
        if (val == 0)
            return fprintf(stderr, "Zero value given"), EXIT_FAILURE;

        *start = val;
        *end = val;
        return EXIT_SUCCESS;
    }

    *colon = '\0';
    if (colon != arg)
    {
        size_t val = atosize_t(arg);
        if (val == 0)
            return fprintf(stderr, "Zero value given"), EXIT_FAILURE;

        *start = val;
    }

    if (colon[1] != '\0')
    {
        size_t val = atosize_t(colon + 1);
        if (val == 0)
            return fprintf(stderr, "Zero value given"), EXIT_FAILURE;

        *end = val;
    }

    return EXIT_SUCCESS;
}

enum strategy parse_strategy(char *arg)
{
    if (!strcmp("no", arg))
        return STRAT_NO;
    if (!strcmp("mpi", arg))
        return STRAT_MPI;
    if (!strcmp("omp", arg))
        return STRAT_OMP;

    return STRAT_INVALID;
}

size_t parse_batch(char *arg)
{
    size_t val = atosize_t(arg);
    if (val == 0)
        fprintf(stderr, "Zero value given");

    return val;
}
