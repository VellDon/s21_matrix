#include "s21_matrix_test.h"

void s21_tests_run_all(void) {
  Suite *list_cases[] = {suite_create_matrix(),    suite_remove_matrix(),
                         suite_eq_matrix(),        suite_sum_matrix(),
                         suite_sub_matrix(),       suite_mult_number_matrix(),
                         suite_mult_matrix(),      suite_transpose_matrix(),
                         suite_calc_complements(), suite_determinant(),
                         suite_inverse_matrix(),   NULL};
  for (Suite **current_testcase = list_cases; *current_testcase != NULL;
       current_testcase++) {
    s21_testcases_run(*current_testcase);
  }
}

void s21_testcases_run(Suite *testcase) {
  static int icounter = 1;
  if (icounter > 0) putchar('\n');
  icounter++;
  SRunner *sr = srunner_create(testcase);
  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_NORMAL);
  srunner_free(sr);
}

double s21_rnd(double dminimum, double dmaximum) {
  double drnd = (double)rand() / RAND_MAX;
  return dminimum + drnd * (dmaximum - dminimum);
}

int main(void) {
  s21_tests_run_all();
  return 0;
}