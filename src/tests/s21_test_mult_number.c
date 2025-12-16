#include "s21_matrix_test.h"

// Корректное умножение матрицы на число
START_TEST(s21_mult_number_test1) {
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  double dnumber = s21_rnd(-10e5, 10e5);
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), OK);
  // ck_assert_int_eq(s21_create_matrix(rows, cols, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mexpected), OK);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX);
      mexpected.matrix[i][j] = mtest.matrix[i][j] * dnumber;
    }
  }
  ck_assert_int_eq(s21_mult_number(&mtest, dnumber, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mtest);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
}
END_TEST

// Корректное умножение матрицы на ноль
START_TEST(s21_mult_number_test2) {
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  double dnumber = 0.0;
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), OK);
  // ck_assert_int_eq(s21_create_matrix(rows, cols, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mexpected), OK);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX);
      mexpected.matrix[i][j] = 0.0;
    }
  }
  ck_assert_int_eq(s21_mult_number(&mtest, dnumber, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mtest);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
}
END_TEST

// Корректное умножение матрицы на отрицательное число
START_TEST(s21_mult_number_test3) {
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  double dnumber = s21_rnd(-10e5, -1);  // только отрицательные числа
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), OK);
  // ck_assert_int_eq(s21_create_matrix(rows, cols, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mexpected), OK);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest.matrix[i][j] = s21_rnd(1, 10);  // положительные значения
      mexpected.matrix[i][j] =
          mtest.matrix[i][j] * dnumber;  // отрицательныме значения
    }
  }
  ck_assert_int_eq(s21_mult_number(&mtest, dnumber, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mtest);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
}
END_TEST

Suite *suite_mult_number_matrix(void) {
  Suite *stest = suite_create(
      "\033[0;32mMultiplying a matrix by a number (s21_mult_number)\033[0m");
  TCase *tctest = tcase_create("Multiplying a matrix by a number");
  tcase_add_loop_test(tctest, s21_mult_number_test1, 0, 10);
  tcase_add_loop_test(tctest, s21_mult_number_test2, 0, 10);
  tcase_add_loop_test(tctest, s21_mult_number_test3, 0, 10);
  suite_add_tcase(stest, tctest);
  return stest;
}
