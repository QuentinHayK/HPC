#ifndef PARSING_H
#define PARSING_H

#include <stddef.h>

enum matrix_type
{
    TYPE_INVALID,
    TYPE_ROW_PTR,
    TYPE_CON_BLK,
    TYPE_SPA_MAT,
    TYPE_CSR_MAT,
    TYPE_ALL_MAT
};

enum strategy
{
    STRAT_INVALID,
    STRAT_NO,
    STRAT_MPI,
    STRAT_OMP
};

enum matrix_type parse_type(const char *arg);
int parse_range(char *arg, size_t *start, size_t *end);
enum strategy parse_strategy(char *arg);
size_t parse_batch(char *arg);

#endif /* !PARSING_H */
