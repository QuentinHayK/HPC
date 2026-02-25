#ifndef MATRIX_SPARSE_H
#define MATRIX_SPARSE_H

#include <stddef.h>

#include "matrix_proto.h"

struct non_zero
{
    size_t i;
    size_t j;
    double nnz;
};

struct matrix_sparse
{
    size_t size;
    struct non_zero *data;
};

typedef struct matrix_sparse matrix_sparse;
matrix_sparse *matrix_sparse_create(size_t size);
matrix_sparse *matrix_sparse_create_vec(const size_t height, const bool init,
                                        const double value);
matrix_sparse *matrix_sparse_create_rnd_vec(const size_t height);
matrix_sparse *matrix_sparse_create_pos_sym(const size_t dim);
void matrix_sparse_destroy(matrix_sparse *matrix);
matrix_sparse *matrix_sparse_add(matrix_sparse *m1, const matrix_sparse *m2,
                                 const bool inplace);
matrix_sparse *matrix_sparse_sub(matrix_sparse *m1, const matrix_sparse *m2,
                                 const bool inplace);
matrix_sparse *matrix_sparse_mul(const matrix_sparse *m1,
                                 const matrix_sparse *m2);
matrix_sparse *matrix_sparse_scalar_mul(matrix_sparse *m, const double value,
                                        const bool inplace);
double matrix_sparse_dot(const matrix_sparse *m1, const matrix_sparse *m2);
bool matrix_sparse_close_to(const matrix_sparse *m1, const matrix_sparse *m2,
                            const double tol);
void matrix_sparse_init(matrix_sparse *m);
matrix_sparse *matrix_sparse_copy(matrix_sparse *m);
void matrix_sparse_print(matrix_sparse *m);
matrix_sparse *matrix_sparse_conj_grad(const matrix_sparse *A, matrix_sparse *b,
                                       const double epsilon);

#endif /* !MATRIX_SPARSE_H */
