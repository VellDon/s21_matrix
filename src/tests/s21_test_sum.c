#include "s21_matrix_test.h"

// Успешное сложение нулевых матриц
START_TEST(s21_sum_test1) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(2, 2, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &mexpected), OK);
  mtest1.matrix[0][0] = mtest1.matrix[0][1] = mtest1.matrix[1][0] =
      mtest1.matrix[1][1] = 0;
  mtest2.matrix[0][0] = mtest2.matrix[0][1] = mtest2.matrix[1][0] =
      mtest2.matrix[1][1] = 0;
  mexpected.matrix[0][0] = mexpected.matrix[0][1] = mexpected.matrix[1][0] =
      mexpected.matrix[1][1] = 0;
  ck_assert_int_eq(s21_sum_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное сложение матриц 2 х 2
START_TEST(s21_sum_test2) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(2, 2, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &mexpected), OK);
  mtest1.matrix[0][0] = 1;
  mtest1.matrix[0][1] = 2;
  mtest1.matrix[1][0] = 3;
  mtest1.matrix[1][1] = 4;
  mtest2.matrix[0][0] = 4;
  mtest2.matrix[0][1] = 3;
  mtest2.matrix[1][0] = 2;
  mtest2.matrix[1][1] = 1;
  mexpected.matrix[0][0] = 5;
  mexpected.matrix[0][1] = 5;
  mexpected.matrix[1][0] = 5;
  mexpected.matrix[1][1] = 5;
  ck_assert_int_eq(s21_sum_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное сложение одинаковых матриц с равными элементами
START_TEST(s21_sum_test3) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(3, 3, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &mexpected), OK);
  mtest1.matrix[0][0] = mtest2.matrix[0][0] = 1;
  mtest1.matrix[0][1] = mtest2.matrix[0][1] = 1;
  mtest1.matrix[0][2] = mtest2.matrix[0][2] = 1;
  mtest1.matrix[1][0] = mtest2.matrix[1][0] = 1;
  mtest1.matrix[1][1] = mtest2.matrix[1][1] = 1;
  mtest1.matrix[1][2] = mtest2.matrix[1][2] = 1;
  mtest1.matrix[2][0] = mtest2.matrix[2][0] = 1;
  mtest1.matrix[2][1] = mtest2.matrix[2][1] = 1;
  mtest1.matrix[2][2] = mtest2.matrix[2][2] = 1;
  mexpected.matrix[0][0] = mexpected.matrix[0][1] = mexpected.matrix[0][2] = 2;
  mexpected.matrix[1][0] = mexpected.matrix[1][1] = mexpected.matrix[1][2] = 2;
  mexpected.matrix[2][0] = mexpected.matrix[2][1] = mexpected.matrix[2][2] = 2;
  ck_assert_int_eq(s21_sum_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное сложение "единичных" матриц
START_TEST(s21_sum_test4) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(3, 3, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &mexpected), OK);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      mtest1.matrix[i][j] = mtest2.matrix[i][j] = (i == j ? 1 : 0);
      mexpected.matrix[i][j] = 2 * (i == j ? 1 : 0);
    }
  }
  ck_assert_int_eq(s21_sum_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное сложение случайно сгенерированных 2-х матриц
START_TEST(s21_sum_test5) {
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(rows, cols, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mexpected), OK);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest1.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX / 2);
      mtest2.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX / 2);
      mexpected.matrix[i][j] = mtest1.matrix[i][j] + mtest2.matrix[i][j];
    }
  }
  ck_assert_int_eq(s21_sum_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Неуспешное сложение случайно сгенерированных 2-х матриц разных размеров
START_TEST(s21_sum_test6) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  const int rows1 = rand() % 100 + 1;
  const int cols1 = rand() % 100 + 1;
  const int rows2 = rand() % 100 + 1;
  const int cols2 = rand() % 100 + 1;
  ck_assert_int_eq(s21_create_matrix(rows1, cols1, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(rows2, cols2, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(rows1, cols1, &mresult), OK);
  for (int i = 0; i < rows1; i++) {
    for (int j = 0; j < cols1; j++) {
      mtest1.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX / 2);
    }
  }
  for (int i = 0; i < rows2; i++) {
    for (int j = 0; j < cols2; j++) {
      mtest2.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX / 2);
    }
  }
  ck_assert_int_eq(s21_sum_matrix(&mtest1, &mtest2, &mresult), ERROR);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

Suite *suite_sum_matrix(void) {
  Suite *stest = suite_create(
      "\033[0;32mAddition of two matrices (s21_sum_matrix)\033[0m");
  TCase *tctest = tcase_create("Addition of two matrices");
  tcase_add_test(tctest, s21_sum_test1);
  tcase_add_test(tctest, s21_sum_test2);
  tcase_add_test(tctest, s21_sum_test3);
  tcase_add_test(tctest, s21_sum_test4);
  tcase_add_loop_test(tctest, s21_sum_test5, 0, 10);
  tcase_add_loop_test(tctest, s21_sum_test6, 0, 10);
  suite_add_tcase(stest, tctest);
  return stest;
}
