#include "classic/matrix_block.h"
#include "classic/matrix_row.h"
#include "classic/matrix_sparse.h"
#include "utils/parsing.h"
// #include "classic/matrix_csr.h"

matrix_blk *matrix_blk_conj_grad(const matrix_blk *A, matrix_blk *b,
                                 const double epsilon)
{
    matrix_blk *x = matrix_blk_create(A->height, 1);
    matrix_blk_full(x, 1);

    matrix_blk *Ax = matrix_blk_mul(A, x);
    matrix_blk *r = matrix_blk_sub(b, Ax, false);
    matrix_blk_destroy(Ax);
    matrix_blk *p = matrix_blk_copy(r);

    matrix_blk *Ap = NULL;
    matrix_blk *ap = NULL;
    double dot_prod = matrix_blk_dot(r, r);
    while (dot_prod > epsilon)
    {
        double alpha =
            dot_prod / matrix_blk_dot(p, (Ap = matrix_blk_mul(A, p)));
        matrix_blk_add(x, (ap = matrix_blk_scalar_mul(p, alpha, false)), true);
        matrix_blk_sub(r, matrix_blk_scalar_mul(Ap, alpha, true), true);
        double tmp = matrix_blk_dot(r, r);
        double beta = tmp / dot_prod;
        dot_prod = tmp;
        matrix_blk_add(matrix_blk_scalar_mul(p, beta, true), r, true);

        matrix_blk_destroy(Ap);
        matrix_blk_destroy(ap);
    }

    matrix_blk_destroy(r);
    matrix_blk_destroy(p);
    return x;
}

matrix_sparse *matrix_sparse_conj_grad(const matrix_sparse *A, matrix_sparse *b,
                                       const double epsilon)
{
    matrix_sparse *x = matrix_sparse_create(b->size, 1);
    matrix_sparse_full(x, 1);

    matrix_sparse *Ax = matrix_sparse_mul(A, x);
    matrix_sparse *r = matrix_sparse_sub(b, Ax, false);
    matrix_sparse_destroy(Ax);
    matrix_sparse *p = matrix_sparse_copy(r);

    matrix_sparse *Ap = NULL;
    matrix_sparse *ap = NULL;
    double dot_prod = matrix_sparse_dot(r, r);
    while (dot_prod > epsilon)
    {
        double alpha =
            dot_prod / matrix_sparse_dot(p, (Ap = matrix_sparse_mul(A, p)));
        matrix_sparse_add(x, (ap = matrix_sparse_scalar_mul(p, alpha, false)),
                          true);
        matrix_sparse_sub(r, matrix_sparse_scalar_mul(Ap, alpha, true), true);
        double tmp = matrix_sparse_dot(r, r);
        double beta = tmp / dot_prod;
        dot_prod = tmp;
        matrix_sparse_add(matrix_sparse_scalar_mul(p, beta, true), r, true);

        matrix_sparse_destroy(Ap);
        matrix_sparse_destroy(ap);
    }

    matrix_sparse_destroy(r);
    matrix_sparse_destroy(p);
    return x;
}

void *conjugated_gradient(enum matrix_type type, const void *A, void *b,
                          const double epsilon)
{
    switch (type)
    {
    case TYPE_ROW_PTR:
        return matrix_row_conj_grad(A, b, epsilon);
    case TYPE_CON_BLK:
        return matrix_blk_conj_grad(A, b, epsilon);
    case TYPE_SPA_MAT:
        return matrix_sparse_conj_grad(A, b, epsilon);
    case TYPE_CSR_MAT:
        return NULL;
    default:
        return NULL;
    }
}
