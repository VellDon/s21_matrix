#include "s21_matrix_test.h"

// Успешное умножение на нулевую матрицу
START_TEST(s21_mult_matrix_test1) {
  int rows = 3;
  int cols = 3;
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
      mtest1.matrix[i][j] = 1.0;
    }
  }
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest2.matrix[i][j] = 0.0;
    }
  }
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mexpected.matrix[i][j] = 0.0;
    }
  }
  ck_assert_int_eq(s21_mult_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное умножение на единичную матрицу
START_TEST(s21_mult_matrix_test2) {
  int size = 3;
  matrix_t mtest = {0};
  matrix_t mexpected = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest), OK);
  ck_assert_int_eq(s21_create_matrix(size, size, &mexpected), OK);
  // ck_assert_int_eq(s21_create_matrix(size, size, &mresult), OK);
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      mtest.matrix[i][j] = s21_rnd(-10e5, 10e5);
    }
  }
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      mexpected.matrix[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }
  ck_assert_int_eq(s21_mult_matrix(&mtest, &mexpected, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mtest, &mresult), SUCCESS);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное умножение квадратных матриц с одинаковой размерностью
START_TEST(s21_mult_matrix_test3) {
  int size = 4;
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(size, size, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(size, size, &mexpected), OK);
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      mtest1.matrix[i][j] = 10;
      mtest2.matrix[i][j] = 20;
      mexpected.matrix[i][j] = 0;
    }
  }
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      for (int k = 0; k < size; k++) {
        mexpected.matrix[i][j] += mtest1.matrix[i][k] * mtest2.matrix[k][j];
      }
    }
  }
  ck_assert_int_eq(s21_mult_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное умножение матриц
START_TEST(s21_mult_matrix_test4) {
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(cols, rows, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(rows, rows, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(rows, rows, &mexpected), OK);
  // if (mresult.matrix == NULL || mexpected.matrix == NULL) {
  //   s21_remove_matrix(&mtest1);
  //   s21_remove_matrix(&mtest2);
  //   return;
  // }
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest1.matrix[i][j] = s21_rnd(-10e10, 10e10);
    }
  }
  for (int i = 0; i < cols; i++) {
    for (int j = 0; j < rows; j++) {
      mtest2.matrix[i][j] = s21_rnd(-10e10, 10e10);
    }
  }
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < rows; j++) {
      mexpected.matrix[i][j] = 0;
      for (int k = 0; k < cols; k++) {
        mexpected.matrix[i][j] += mtest1.matrix[i][k] * mtest2.matrix[k][j];
      }
    }
  }
  ck_assert_int_eq(s21_mult_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное умножение "единичных" матриц
START_TEST(s21_mult_matrix_test5) {
  const int rows1 = 2;
  const int cols1 = 3;
  const int cols2 = 2;
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(rows1, cols1, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(cols1, cols2, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(rows1, cols2, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(rows1, cols2, &mexpected), OK);
  for (int i = 0, inumber = 10; i < rows1; i++) {
    for (int j = 0; j < cols1; j++) {
      mtest1.matrix[i][j] = inumber++;
    }
  }
  for (int i = 0, inumber = 16; i < cols1; i++) {
    for (int j = 0; j < cols2; j++) {
      mtest2.matrix[i][j] = inumber++;
    }
  }
  mexpected.matrix[0][0] =
      10 * 16 + 11 * 18 + 12 * 20;  // 10*16 + 11*18 + 12*20 = 418
  mexpected.matrix[0][1] =
      10 * 17 + 11 * 19 + 12 * 21;  // 10*17 + 11*19 + 12*21 = 439
  mexpected.matrix[1][0] =
      13 * 16 + 14 * 18 + 15 * 20;  // 13*16 + 14*18 + 15*20 = 559
  mexpected.matrix[1][1] =
      13 * 17 + 14 * 19 + 15 * 21;  // 13*17 + 14*19 + 15*21 = 583
  ck_assert_int_eq(s21_mult_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Неуспешное умножение матриц с отрицательными размерностями
START_TEST(s21_mult_matrix_test6) {
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  rows = -rows;
  cols = -cols;
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest1), INCORRECT);
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest2), INCORRECT);
  // ck_assert_int_eq(s21_create_matrix(rows, cols, &mresult), INCORRECT);
  ck_assert_int_eq(s21_mult_matrix(&mtest1, &mtest2, &mresult), INCORRECT);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Неуспешное умножение матриц с разными размерностями
START_TEST(s21_mult_matrix_test7) {
  int rows1 = 5;
  int cols1 = 5;
  int rows2 = 6;
  int cols2 = 7;
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(rows1, cols1, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(rows2, cols2, &mtest2), OK);
  ck_assert_int_eq(s21_mult_matrix(&mtest1, &mtest2, &mresult), ERROR);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

Suite *suite_mult_matrix(void) {
  Suite *stest = suite_create(
      "\033[0;32mMultiplying two matrices (s21_mult_matrix)\033[0m");
  TCase *tctest = tcase_create("Multiplying two matrices");
  tcase_add_test(tctest, s21_mult_matrix_test1);
  tcase_add_test(tctest, s21_mult_matrix_test2);
  tcase_add_test(tctest, s21_mult_matrix_test3);
  tcase_add_loop_test(tctest, s21_mult_matrix_test4, 0, 10);
  tcase_add_loop_test(tctest, s21_mult_matrix_test5, 0, 10);
  tcase_add_test(tctest, s21_mult_matrix_test6);
  tcase_add_test(tctest, s21_mult_matrix_test7);
  suite_add_tcase(stest, tctest);
  return stest;
}
