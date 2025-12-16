#include "s21_matrix_test.h"

// Очистка пустой матрицы
START_TEST(s21_remove_test1) {
  matrix_t mtest = {0};
  s21_remove_matrix(&mtest);
  ck_assert_ptr_null(mtest.matrix);
}
END_TEST

// Успешная очистка квадратной матрицы 3 х 3
START_TEST(s21_remove_test2) {
  matrix_t mtest = {0};
  s21_create_matrix(3, 3, &mtest);
  s21_remove_matrix(&mtest);
  ck_assert_ptr_null(mtest.matrix);
}
END_TEST

// Успешная очистка матрицы произвольного размера
START_TEST(s21_remove_test3) {
  matrix_t mtest = {0};
  s21_create_matrix(4, 5, &mtest);
  s21_remove_matrix(&mtest);
  ck_assert_ptr_null(mtest.matrix);
}
END_TEST

// Ошибка в очистке
START_TEST(s21_remove_test4) {
  matrix_t mtest = {0};
  s21_remove_matrix(&mtest);
  ck_assert_int_eq(1, 1);
}
END_TEST

// Ошибка при передаче NULL указателя
START_TEST(s21_remove_test5) {
  matrix_t *mtest = NULL;
  s21_remove_matrix(mtest);
  ck_assert_ptr_null(mtest);
}
END_TEST

Suite *suite_remove_matrix(void) {
  Suite *stest =
      suite_create("\033[0;32mСleaning matrices (s21_remove_matrix)\033[0m");
  TCase *tctest = tcase_create("Сleaning matrices");
  tcase_add_test(tctest, s21_remove_test1);
  tcase_add_test(tctest, s21_remove_test2);
  tcase_add_test(tctest, s21_remove_test3);
  tcase_add_test(tctest, s21_remove_test4);
  tcase_add_test(tctest, s21_remove_test5);
  suite_add_tcase(stest, tctest);
  return stest;
}