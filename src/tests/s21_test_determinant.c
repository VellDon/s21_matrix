#include "s21_matrix_test.h"

// Матрица 3х3 имеют нулевой детерминант
START_TEST(s21_determinant_test1) {
  const int size = 3;
  double dresult = 0;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest), OK);
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      mtest.matrix[i][j] = j;
    }
  }
  ck_assert_int_eq(s21_determinant(&mtest, &dresult), OK);
  ck_assert_double_eq_tol(dresult, 0, 1e-6);
  s21_remove_matrix(&mtest);
}
END_TEST

// Матрица 4х4 имеют нулевой детерминант
START_TEST(s21_determinant_test2) {
  const int size = 4;
  double dresult = 0;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest), OK);
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      mtest.matrix[i][j] = j;
    }
  }
  ck_assert_int_eq(s21_determinant(&mtest, &dresult), OK);
  ck_assert_double_eq_tol(dresult, 0, 1e-6);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное вычисление детерминанта матрицы 1х1
START_TEST(s21_determinant_test3) {
  const int size = 1;
  double dresult = 0;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest), OK);
  mtest.matrix[0][0] = -5;
  ck_assert_int_eq(s21_determinant(&mtest, &dresult), OK);
  ck_assert_double_eq_tol(dresult, -5, 1e-6);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное вычисление детерминанта матрицы 2х2
START_TEST(s21_determinant_test4) {
  const int size = 2;
  double dresult = 0;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest), OK);
  mtest.matrix[0][0] = -5;
  mtest.matrix[0][1] = -4;
  mtest.matrix[1][0] = -2;
  mtest.matrix[1][1] = -3;
  ck_assert_int_eq(s21_determinant(&mtest, &dresult), OK);
  ck_assert_double_eq_tol(dresult, 7, 1e-6);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное вычисление детерминанта матрицы 3х3
START_TEST(s21_determinant_test5) {
  const int size = 3;
  double dresult = 0;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest), OK);
  mtest.matrix[0][0] = 2;
  mtest.matrix[0][1] = 3;
  mtest.matrix[0][2] = 1;
  mtest.matrix[1][0] = 7;
  mtest.matrix[1][1] = 4;
  mtest.matrix[1][2] = 1;
  mtest.matrix[2][0] = 9;
  mtest.matrix[2][1] = -2;
  mtest.matrix[2][2] = 1;
  ck_assert_int_eq(s21_determinant(&mtest, &dresult), OK);
  ck_assert_double_eq_tol(dresult, -32, 1e-6);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное вычисление детерминанта матрицы 5х5
START_TEST(s21_determinant_test6) {
  const int size = 5;
  double dresult = 0;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest), OK);
  mtest.matrix[0][0] = 0;  //
  mtest.matrix[0][1] = 6;
  mtest.matrix[0][2] = -2;
  mtest.matrix[0][3] = -1;
  mtest.matrix[0][4] = 5;

  mtest.matrix[1][0] = 0;  //
  mtest.matrix[1][1] = 0;  //
  mtest.matrix[1][2] = 0;  //
  mtest.matrix[1][3] = -9;
  mtest.matrix[1][4] = -7;

  mtest.matrix[2][0] = 0;  //
  mtest.matrix[2][1] = 15;
  mtest.matrix[2][2] = 35;
  mtest.matrix[2][3] = 0;  //
  mtest.matrix[2][4] = 0;  //

  mtest.matrix[3][0] = 0;  //
  mtest.matrix[3][1] = -1;
  mtest.matrix[3][2] = -11;
  mtest.matrix[3][3] = -2;
  mtest.matrix[3][4] = 1;

  mtest.matrix[4][0] = -2;
  mtest.matrix[4][1] = -2;
  mtest.matrix[4][2] = 3;
  mtest.matrix[4][3] = 0;  //
  mtest.matrix[4][4] = -2;

  ck_assert_int_eq(s21_determinant(&mtest, &dresult), OK);
  ck_assert_double_eq_tol(dresult, 2480, 1e-6);
  s21_remove_matrix(&mtest);
}
END_TEST

// Неуспешное вычисление детерминанта неквадратной матрицы
START_TEST(s21_determinant_test7) {
  const int rows = 4;
  const int cols = 5;
  double dresult = 0;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), OK);
  ck_assert_int_eq(s21_determinant(&mtest, &dresult), ERROR);
  s21_remove_matrix(&mtest);
}
END_TEST

Suite *suite_determinant(void) {
  Suite *stest = suite_create(
      "\033[0;32mCalculation of the determinant of a matrix "
      "(s21_determinant)\033[0m");
  TCase *tctest = tcase_create("Calculation of the determinant of a matrix");
  tcase_add_test(tctest, s21_determinant_test1);
  tcase_add_test(tctest, s21_determinant_test2);
  tcase_add_test(tctest, s21_determinant_test3);
  tcase_add_test(tctest, s21_determinant_test4);
  tcase_add_test(tctest, s21_determinant_test5);
  tcase_add_test(tctest, s21_determinant_test6);
  tcase_add_test(tctest, s21_determinant_test7);
  suite_add_tcase(stest, tctest);
  return stest;
}
