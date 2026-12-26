#include <check.h>
#include <stdlib.h>

Suite *my_snprintf_suite(void);

int main(void)
{
    Suite *suite = my_snprintf_suite();
    SRunner *runner = srunner_create(suite);

    srunner_run_all(runner, CK_NORMAL);

    int failed = srunner_ntests_failed(runner);

    srunner_free(runner);

    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
