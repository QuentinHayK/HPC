#include "classic/matrix_sparse.h"

#include <err.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils/random.h"

matrix_sparse *matrix_sparse_create(size_t size)
{
    matrix_sparse *matrix = malloc(sizeof(matrix_sparse));
    if (!matrix)
        perror("malloc"), errx(EXIT_FAILURE, NULL);

    matrix->size = size;
    matrix->data = calloc(size, sizeof(struct non_zero));
    return matrix;
}

matrix_sparse *matrix_sparse_create_vec(size_t height, const bool init,
                                        const double value)
{
    matrix_sparse *matrix = matrix_sparse_create(height);
    if (init)
        for (size_t i = 0; i < height; i++)
            matrix->data[i] = (struct non_zero){ .i = 0, .j = i, .nnz = value };

    return matrix;
}

matrix_sparse *matrix_sparse_create_rnd_vec(const size_t height)
{
    matrix_sparse *matrix = matrix_sparse_create_vec(height, false, 0);
    for (size_t i = 0; i < height; i++)
        matrix->data[i] =
            (struct non_zero){ .i = 0, .j = i, .nnz = uniform_randd() };

    return matrix;
}

matrix_sparse *matrix_sparse_create_pos_sym(const size_t dim)
{
    matrix_sparse *m = matrix_sparse_create(dim + 2 * (dim - 1));
    for (size_t i = 0; i < dim; i++)
        m->data[i] =
            (struct non_zero){ .i = i, .j = i, .nnz = uniform_randd() };

    for (size_t i = dim; i < m->size; i += 2)
    {
        double val = uniform_randd();
        m->data[i] = (struct non_zero){ .i = i, .j = i + 1, .nnz = val };
        m->data[i + 1] = (struct non_zero){ .i = i + 1, .j = i, .nnz = val };
    }

    return m;
}

void matrix_sparse_destroy(matrix_sparse *matrix)
{
    free(matrix->data);
    free(matrix);
}
matrix_sparse *matrix_sparse_add(matrix_sparse *m1, const matrix_sparse *m2,
                                 const bool inplace)
{
    if (!inplace)
    {
        matrix_sparse *result = malloc(sizeof(struct matrix_sparse));
        if (!result)
            perror("malloc"), errx(EXIT_FAILURE, NULL);

        struct non_zero *temp_data =
            malloc((m1->size + m2->size) * sizeof(struct non_zero));
        if (!temp_data)
        {
            free(result);
            perror("malloc"), errx(EXIT_FAILURE, NULL);
        }

        for (size_t i = 0; i < m1->size; i++)
            temp_data[i] = m1->data[i];

        size_t pos = m1->size;
        for (size_t i = 0; i < m2->size; i++)
        {
            bool found = false;
            for (size_t j = 0; j < m1->size; j++)
            {
                if (m1->data[j].i == m2->data[i].i
                    && m1->data[j].j == m2->data[i].j)
                {
                    temp_data[j].nnz += m2->data[i].nnz;
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                temp_data[pos] = m2->data[i];
                pos++;
            }
        }

        struct non_zero *result_data = malloc(pos * sizeof(struct non_zero));
        if (!result_data)
        {
            free(temp_data);
            free(result);
            perror("malloc"), errx(EXIT_FAILURE, NULL);
        }
        for (size_t i = 0; i < pos; i++)
            result_data[i] = temp_data[i];

        result->size = pos;
        result->data = result_data;

        free(temp_data);
        return result;
    }
    else
    {
        for (size_t i = 0; i < m2->size; i++)
        {
            bool found = false;
            for (size_t j = 0; j < m1->size; j++)
            {
                if (m1->data[j].i == m2->data[i].i
                    && m1->data[j].j == m2->data[i].j)
                {
                    m1->data[j].nnz += m2->data[i].nnz;
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                m1->size++;
                m1->data =
                    realloc(m1->data, m1->size * sizeof(struct non_zero));
                if (!m1->data)
                    perror("realloc"), errx(EXIT_FAILURE, NULL);

                m1->data[m1->size - 1] = m2->data[i];
            }
        }
        return m1;
    }
}

matrix_sparse *matrix_sparse_sub(matrix_sparse *m1, const matrix_sparse *m2,
                                 const bool inplace)
{
    if (!inplace)
    {
        matrix_sparse *result = malloc(sizeof(struct matrix_sparse));
        if (!result)
            perror("malloc"), errx(EXIT_FAILURE, NULL);

        struct non_zero *temp_data =
            malloc((m1->size + m2->size) * sizeof(struct non_zero));
        if (!temp_data)
        {
            free(result);
            perror("malloc"), errx(EXIT_FAILURE, NULL);
        }

        for (size_t i = 0; i < m1->size; i++)
            temp_data[i] = m1->data[i];

        size_t pos = m1->size;
        for (size_t i = 0; i < m2->size; i++)
        {
            bool found = false;
            for (size_t j = 0; j < m1->size; j++)
            {
                if (m1->data[j].i == m2->data[i].i
                    && m1->data[j].j == m2->data[i].j)
                {
                    temp_data[j].nnz -= m2->data[i].nnz;
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                temp_data[pos] = m2->data[i];
                temp_data[pos].nnz *= -1;
                pos++;
            }
        }

        struct non_zero *result_data = malloc(pos * sizeof(struct non_zero));
        if (!result_data)
        {
            free(temp_data);
            free(result);
            perror("malloc"), errx(EXIT_FAILURE, NULL);
        }

        for (size_t i = 0; i < pos; i++)
            result_data[i] = temp_data[i];

        result->size = pos;
        result->data = result_data;
        free(temp_data);

        return result;
    }
    else
    {
        for (size_t i = 0; i < m2->size; i++)
        {
            bool found = false;
            for (size_t j = 0; j < m1->size; j++)
            {
                if (m1->data[j].i == m2->data[i].i
                    && m1->data[j].j == m2->data[i].j)
                {
                    m1->data[j].nnz -= m2->data[i].nnz;
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                m1->size++;
                m1->data =
                    realloc(m1->data, m1->size * sizeof(struct non_zero));
                if (!m1->data)
                    perror("realloc"), errx(EXIT_FAILURE, NULL);

                m1->data[m1->size - 1] = m2->data[i];
                m1->data[m1->size - 1].nnz *= -1;
            }
        }
        return m1;
    }
}

matrix_sparse *matrix_sparse_mul(const matrix_sparse *m1,
                                 const matrix_sparse *m2)
{
    matrix_sparse *result = malloc(sizeof(struct matrix_sparse));
    if (!result)
        perror("malloc"), errx(EXIT_FAILURE, NULL);
    struct non_zero *temp_data =
        malloc(m1->size * m2->size * sizeof(struct non_zero));
    if (!temp_data)
    {
        free(result);
        perror("malloc"), errx(EXIT_FAILURE, NULL);
    }

    size_t pos = 0;
    for (size_t i = 0; i < m1->size; i++)
    {
        for (size_t j = 0; j < m2->size; j++)
        {
            if (m1->data[i].j == m2->data[j].i)
            {
                double product = m1->data[i].nnz * m2->data[j].nnz;
                bool found = false;
                for (size_t k = 0; k < pos; k++)
                {
                    if (temp_data[k].i == m1->data[i].i
                        && temp_data[k].j == m2->data[j].j)
                    {
                        temp_data[k].nnz += product;
                        found = true;
                        break;
                    }
                }
                if (!found)
                {
                    temp_data[pos].i = m1->data[i].i;
                    temp_data[pos].j = m2->data[j].j;
                    temp_data[pos].nnz = product;
                    pos++;
                }
            }
        }
    }

    struct non_zero *result_data = malloc(pos * sizeof(struct non_zero));
    if (!result_data)
    {
        free(temp_data);
        free(result);
        perror("malloc"), errx(EXIT_FAILURE, NULL);
    }

    for (size_t i = 0; i < pos; i++)
        result_data[i] = temp_data[i];

    result->size = pos;
    result->data = result_data;
    free(temp_data);

    return result;
}

matrix_sparse *matrix_sparse_scalar_mul(matrix_sparse *m, const double value,
                                        const bool inplace)
{
    if (!inplace)
    {
        matrix_sparse *result = malloc(sizeof(struct matrix_sparse));
        if (!result)
            perror("malloc"), errx(EXIT_FAILURE, NULL);

        struct non_zero *result_data =
            malloc(m->size * sizeof(struct non_zero));
        if (!result_data)
        {
            free(result);
            perror("malloc"), errx(EXIT_FAILURE, NULL);
        }

        for (size_t i = 0; i < m->size; i++)
        {
            result_data[i] = m->data[i];
            result_data[i].nnz *= value;
        }

        result->size = m->size;
        result->data = result_data;

        return result;
    }
    else
    {
        for (size_t i = 0; i < m->size; i++)
            m->data[i].nnz *= value;

        return m;
    }
}

double matrix_sparse_dot(const matrix_sparse *m1, const matrix_sparse *m2)
{
    double dot_product = 0.0;

    for (size_t i = 0; i < m1->size; i++)
    {
        for (size_t j = 0; j < m2->size; j++)
        {
            if (m1->data[i].i == m2->data[j].i
                && m1->data[i].j == m2->data[j].j)
            {
                dot_product += m1->data[i].nnz * m2->data[j].nnz;
                break;
            }
        }
    }

    return dot_product;
}

bool matrix_sparse_close_to(const matrix_sparse *m1, const matrix_sparse *m2,
                            const double tol)
{
    if (m1->size != m2->size)
        return false;

    for (size_t i = 0; i < m1->size; i++)
    {
        bool found = false;
        for (size_t j = 0; j < m2->size; j++)
        {
            if (m1->data[i].i == m2->data[j].i
                && m1->data[i].j == m2->data[j].j)
            {
                double diff = fabs(m1->data[i].nnz - m2->data[j].nnz);
                double max_val =
                    fmax(fabs(m1->data[i].nnz), fabs(m2->data[j].nnz));
                if (diff > tol * max_val)
                    return false;
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }

    return true;
}

matrix_sparse *matrix_sparse_copy(matrix_sparse *m)
{
    matrix_sparse *copy = malloc(sizeof(struct matrix_sparse));
    if (!copy)
        perror("malloc"), errx(EXIT_FAILURE, NULL);

    copy->size = m->size;
    copy->data = malloc(m->size * sizeof(struct non_zero));
    if (!copy->data)
    {
        free(copy);
        perror("malloc"), errx(EXIT_FAILURE, NULL);
    }

    for (size_t i = 0; i < m->size; i++)
        copy->data[i] = m->data[i];

    return copy;
}

void matrix_sparse_print(matrix_sparse *m)
{
    printf("Sparse Matrix (size: %zu):\n", m->size);
    for (size_t i = 0; i < m->size; i++)
    {
        printf("  (%zu, %zu): %f\n", m->data[i].i, m->data[i].j,
               m->data[i].nnz);
    }
}

matrix_sparse *matrix_sparse_conj_grad(const matrix_sparse *A, matrix_sparse *b,
                                       const double epsilon)
{
    matrix_sparse *x = matrix_sparse_create_vec(b->size, true, 1);
    matrix_sparse *Ax = matrix_sparse_mul(A, x);
    matrix_sparse *r = matrix_sparse_sub(b, Ax, false);
    matrix_sparse_destroy(Ax);
    matrix_sparse *p = matrix_sparse_copy(r);

    // A . p_k
    matrix_sparse *Ap = NULL;
    // a_k . p_k
    matrix_sparse *ap = NULL;
    double dot_prod = matrix_sparse_dot(r, r);
    while (dot_prod > epsilon)
    // (void)epsilon;
    // for (size_t i = 0; i < A->width; i++)
    {
        // a_k = <r_k, r_k> / <p_k, Ap_k>
        double alpha =
            dot_prod / matrix_sparse_dot(p, (Ap = matrix_sparse_mul(A, p)));

        // x_{k + 1} = x_k + a_k p_k
        matrix_sparse_add(x, (ap = matrix_sparse_scalar_mul(p, alpha, false)),
                          true);

        // r_{k + 1} = r_k - a_k A p_k
        matrix_sparse_sub(r, matrix_sparse_scalar_mul(Ap, alpha, true), true);

        // beta_k = <r_{k + 1}, r_{k + 1}> / <r_k, r_k>
        double tmp = matrix_sparse_dot(r, r);
        double beta = tmp / dot_prod;
        dot_prod = tmp;

        // p_{k + 1} = r_{k + 1} + beta_k p_k
        matrix_sparse_add(matrix_sparse_scalar_mul(p, beta, true), r, true);

        matrix_sparse_destroy(Ap);
        matrix_sparse_destroy(ap);
    }

    matrix_sparse_destroy(r);
    matrix_sparse_destroy(p);
    return x;
}
