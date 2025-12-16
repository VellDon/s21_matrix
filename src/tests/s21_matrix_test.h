#ifndef S21_MATRIX_TEST_H_
#define S21_MATRIX_TEST_H_

#include <check.h>
#include <time.h>
#include <unistd.h>

#include "../s21_matrix.h"

Suite *suite_create_matrix(void);
Suite *suite_remove_matrix(void);
Suite *suite_eq_matrix(void);
Suite *suite_sum_matrix(void);
Suite *suite_sub_matrix(void);
Suite *suite_mult_number_matrix(void);
Suite *suite_mult_matrix(void);
Suite *suite_transpose_matrix(void);
Suite *suite_calc_complements(void);
Suite *suite_determinant(void);
Suite *suite_inverse_matrix(void);
void s21_tests_run_all(void);
void s21_testcases_run(Suite *testcase);
double s21_rnd(double dminimum, double dmaximum);

#endif  // S21_MATRIX_TEST_H_