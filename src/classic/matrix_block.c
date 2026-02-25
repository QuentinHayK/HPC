#include "classic/matrix_block.h"

#include <err.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils/random.h"

#define LOOP_BEG(height, width)                                                \
    for (size_t i = 0; i < height; ++i)                                        \
        for (size_t j = 0; j < width; ++j)                                     \
        {
#define LOOP_END() }

matrix_blk *matrix_blk_create(const size_t height, const size_t width)
{
    matrix_blk *matrix = malloc(sizeof(struct matrix_blk));
    if (!matrix)
        perror("malloc"), errx(EXIT_FAILURE, NULL);

    matrix->width = width;
    matrix->height = height;
    matrix->data = calloc(width * height, sizeof(double));
    if (!matrix->data)
    {
        free(matrix);
        perror("malloc"), errx(EXIT_FAILURE, NULL);
    }

    return matrix;
}

matrix_blk *matrix_blk_create_vec(const size_t height, const bool init,
                                  const double value)
{
    matrix_blk *m = matrix_blk_create(height, 1);
    if (init)
        for (size_t i = 0; i < height; i++)
            m->data[i] = value;

    return m;
}

matrix_blk *matrix_blk_create_rnd_vec(const size_t height)
{
    matrix_blk *m = matrix_blk_create(height, 1);
    for (size_t i = 0; i < height; i++)
        m->data[i] = uniform_randd();

    return m;
}

matrix_blk *matrix_blk_create_pos_sym(const size_t dim)
{
    matrix_blk *m = matrix_blk_create(dim, dim);
    for (size_t i = 0; i < dim; i++)
        for (size_t j = i; j < dim; j++)
        {
            m->data[i * dim + j] = randd(0, 10);
            m->data[j * dim + i] = m->data[i * dim + j];
        }

    return m;
}

void matrix_blk_destroy(matrix_blk *matrix)
{
    free(matrix->data), free(matrix);
}

matrix_blk *matrix_blk_copy(matrix_blk *matrix)
{
    matrix_blk *copy = matrix_blk_create(matrix->height, matrix->width);
    if (!copy)
        return NULL;

    size_t c = 0;
    LOOP_BEG(matrix->height, matrix->width)
    copy->data[c] = matrix->data[c];
    c++;
    LOOP_END()

    return copy;
}

void matrix_blk_print(matrix_blk *matrix)
{
    for (size_t i = 0; i < 5; ++i)
        putchar('=');
    putchar('\n');

    size_t pos = 0;
    for (size_t i = 0; i < matrix->height; ++i)
    {
        putchar('|');
        for (size_t j = 0; j < matrix->width; ++j)
        {
            printf(matrix->data[pos] > 0 ? " %0.3f|" : "%0.3f|",
                   matrix->data[pos]);
            pos++;
        }
        putchar('\n');
    }

    for (size_t i = 0; i < 5; ++i)
        putchar('=');
    putchar('\n');
}

matrix_blk *matrix_blk_add(matrix_blk *m1, const matrix_blk *m2,
                           const bool inplace)
{
    const size_t height = m1->height;
    const size_t width = m2->width;
    if (height != m2->height || m1->width != width)
        errx(EXIT_FAILURE, "matrix_add: matrices dimensions are not equals");

    matrix_blk *res = inplace ? m1 : matrix_blk_create(height, width);
    double *d1 = m1->data;
    double *d2 = m2->data;
    double *d = res->data;
    size_t pos = 0;
    LOOP_BEG(height, width)
    d[pos] = d1[pos] + d2[pos];
    pos++;
    LOOP_END()

    return res;
}

matrix_blk *matrix_blk_sub(matrix_blk *m1, const matrix_blk *m2,
                           const bool inplace)
{
    const size_t height = m1->height;
    const size_t width = m2->width;
    if (height != m2->height || m1->width != width)
        errx(EXIT_FAILURE, "matrix_add: matrices dimensions are not equals");

    matrix_blk *res = inplace ? m1 : matrix_blk_create(height, width);
    double *d1 = m1->data;
    double *d2 = m2->data;
    double *d = res->data;
    size_t pos = 0;
    LOOP_BEG(height, width)
    d[pos] = d1[pos] - d2[pos];
    pos++;
    LOOP_END()

    return res;
}

matrix_blk *matrix_blk_mul(const matrix_blk *m1, const matrix_blk *m2)
{
    if (m1->width != m2->height)
        errx(EXIT_FAILURE, "matrix_mult: dimension error");

    const size_t height = m1->height;
    const size_t width = m2->width;
    const size_t common = m1->width;

    matrix_blk *res = matrix_blk_create(height, width);
    double *d1 = m1->data;
    double *d2 = m2->data;
    double *d = res->data;
    LOOP_BEG(height, width)
    for (size_t k = 0; k < common; ++k)
        d[i * width + j] += d1[i * width + k] * d2[k * width + j];
    LOOP_END()

    return res;
}

matrix_blk *matrix_blk_scalar_mul(matrix_blk *m, const double a,
                                  const bool inplace)
{
    const size_t height = m->height;
    const size_t width = m->width;
    matrix_blk *res = inplace ? m : matrix_blk_create(height, width);
    double *data = m->data;
    double *data_res = res->data;
    size_t pos = 0;
    LOOP_BEG(m->height, m->width)
    data_res[pos] = a * data[pos];
    pos++;
    LOOP_END()

    return res;
}

double matrix_blk_dot(const matrix_blk *m1, const matrix_blk *m2)
{
    const size_t height = m1->height;
    const size_t width = m1->width;
    if (height != m2->height || width != m2->width)
        errx(EXIT_FAILURE, "matrix_dot: dimension error");

    double *d1 = m1->data;
    double *d2 = m2->data;
    double product = 0.f;
    size_t pos = 0;
    LOOP_BEG(height, width)
    product += d1[pos] * d2[pos];
    pos++;
    LOOP_END()

    return product;
}

bool matrix_blk_close_to(const matrix_blk *m1, const matrix_blk *m2,
                         const double tol)
{
    const size_t height = m1->height;
    const size_t width = m1->width;
    if (height != m2->height && width != m2->width)
        return false;

    double *d1 = m1->data;
    double *d2 = m2->data;
    size_t pos = 0;
    LOOP_BEG(height, width)
    if (fabs(d1[pos] - d2[pos]) > tol * fmax(fabs(d2[pos]), fabs(d1[pos])))
        return false;
    pos++;
    LOOP_END()

    return true;
}

matrix_blk *matrix_blk_conj_grad(const matrix_blk *A, matrix_blk *b,
                                 const double epsilon)
{
    matrix_blk *x = matrix_blk_create_vec(A->height, true, 1);
    matrix_blk *Ax = matrix_blk_mul(A, x);
    matrix_blk *r = matrix_blk_sub(b, Ax, false);
    matrix_blk_destroy(Ax);
    matrix_blk *p = matrix_blk_copy(r);

    // A . p_k
    matrix_blk *Ap = NULL;
    // a_k . p_k
    matrix_blk *ap = NULL;
    double dot_prod = matrix_blk_dot(r, r);
    while (dot_prod > epsilon)
    // (void)epsilon;
    // for (size_t i = 0; i < A->width; i++)
    {
        // a_k = <r_k, r_k> / <p_k, Ap_k>
        double alpha =
            dot_prod / matrix_blk_dot(p, (Ap = matrix_blk_mul(A, p)));

        // x_{k + 1} = x_k + a_k p_k
        matrix_blk_add(x, (ap = matrix_blk_scalar_mul(p, alpha, false)), true);

        // r_{k + 1} = r_k - a_k A p_k
        matrix_blk_sub(r, matrix_blk_scalar_mul(Ap, alpha, true), true);

        // beta_k = <r_{k + 1}, r_{k + 1}> / <r_k, r_k>
        double tmp = matrix_blk_dot(r, r);
        double beta = tmp / dot_prod;
        dot_prod = tmp;

        // p_{k + 1} = r_{k + 1} + beta_k p_k
        matrix_blk_add(matrix_blk_scalar_mul(p, beta, true), r, true);

        matrix_blk_destroy(Ap);
        matrix_blk_destroy(ap);
    }

    matrix_blk_destroy(r);
    matrix_blk_destroy(p);
    return x;
}
