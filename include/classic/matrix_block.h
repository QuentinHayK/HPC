#ifndef MATRIX_BLOCK_H
#define MATRIX_BLOCK_H

#include <stdbool.h>
#include <stddef.h>

#include "matrix_proto.h"

struct matrix_blk
{
    size_t width;
    size_t height;
    double *data;
};

MATRIX_DECL(matrix_blk)

#endif /* !MATRIX_BLOCK_H */
