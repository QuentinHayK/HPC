#ifndef MATRIX_ROW_H
#define MATRIX_ROW_H

#include <stdbool.h>
#include <stddef.h>

#include "matrix_proto.h"

struct matrix_row
{
    size_t width;
    size_t height;
    double **data;
};

MATRIX_DECL(matrix_row)

#endif /* !MATRIX_ROW_H */
