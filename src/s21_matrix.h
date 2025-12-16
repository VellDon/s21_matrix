#ifndef S21_MATRIX_H
#define S21_MATRIX_H
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Результирующий код по операциям над матрицами
#define OK 0         // успех
#define INCORRECT 1  // некорректная матрица
#define ERROR 2      // ошибка вычисления

// Результат сравнения матриц
#define SUCCESS 1
#define FAILURE 0
// Структура для матрицы
typedef struct matrix_struct {
  double **matrix;
  int rows;
  int columns;
} matrix_t;

// Функции для работы с матрицами
int s21_create_matrix(int rows, int columns, matrix_t *result);
void s21_remove_matrix(matrix_t *A);

int s21_eq_matrix(matrix_t *A, matrix_t *B);

int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result);
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

int s21_mult_number(matrix_t *A, double number, matrix_t *result);
int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result);

int s21_transpose(matrix_t *A, matrix_t *result);

double s21_minor(matrix_t *A, int row, int col);
int s21_calc_complements(matrix_t *A, matrix_t *result);
int s21_determinant(matrix_t *A, double *result);
int s21_inverse_matrix(matrix_t *A, matrix_t *result);
int s21_cut(int i, int j, matrix_t *A, matrix_t *result);
int s21_is_valid_matrix(matrix_t *matrixA);

#endif  // S21_MATRIX_H

/*Все операции (кроме сравнения матриц) должны возвращать результирующий код:
- 0 — OK;
- 1 — Ошибка, некорректная матрица;
- 2 — Ошибка вычисления (несовпадающие размеры матриц; матрица, для которой
нельзя провести вычисления и т. д.).*/