#include <check.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>

#include "my_snprintf.h"

#define BUFFER_SIZE (sizeof(unsigned long long) * CHAR_BIT)

static int standard_snprintf(char *str, size_t size, const char *format, ...)
{
    va_list args;
    va_start(args, format);

    int result = vsnprintf(str, size, format, args);

    va_end(args);

    return result;
}

START_TEST(test_c)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    int expected_result = snprintf(expected, sizeof(expected), "%c", 'A');
    int actual_result = my_snprintf(actual, sizeof(actual), "%c", 'A');

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_hd)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    short value = -1234;

    int expected_result = snprintf(expected, sizeof(expected), "%hd", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%hd", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_d)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    int value = -123456;

    int expected_result = snprintf(expected, sizeof(expected), "%d", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%d", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_ld)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    long value = -123456789L;

    int expected_result = snprintf(expected, sizeof(expected), "%ld", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%ld", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_lld)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    long long value = -123456789012345LL;

    int expected_result = snprintf(expected, sizeof(expected), "%lld", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%lld", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_hi)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    short value = -1234;

    int expected_result = snprintf(expected, sizeof(expected), "%hi", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%hi", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_i)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    int value = -123456;

    int expected_result = snprintf(expected, sizeof(expected), "%i", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%i", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_li)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    long value = -123456789L;

    int expected_result = snprintf(expected, sizeof(expected), "%li", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%li", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_lli)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    long long value = -123456789012345LL;

    int expected_result = snprintf(expected, sizeof(expected), "%lli", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%lli", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_hx)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    unsigned short value = 0xABCD;

    int expected_result = snprintf(expected, sizeof(expected), "%hx", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%hx", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_x)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    unsigned int value = 0xABCDEF;

    int expected_result = snprintf(expected, sizeof(expected), "%x", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%x", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_lx)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    unsigned long value = 0xABCDEF123456UL;

    int expected_result = snprintf(expected, sizeof(expected), "%lx", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%lx", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_llx)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    unsigned long long value = 0xABCDEF1234567890ULL;

    int expected_result = snprintf(expected, sizeof(expected), "%llx", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%llx", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_ho)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    unsigned short value = 012345;

    int expected_result = snprintf(expected, sizeof(expected), "%ho", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%ho", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_o)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    unsigned int value = 01234567;

    int expected_result = snprintf(expected, sizeof(expected), "%o", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%o", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_lo)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    unsigned long value = 012345670123UL;

    int expected_result = snprintf(expected, sizeof(expected), "%lo", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%lo", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_llo)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    unsigned long long value = 012345670123456ULL;

    int expected_result = snprintf(expected, sizeof(expected), "%llo", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%llo", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_s)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    const char *value = "Hello, world!";

    int expected_result = snprintf(expected, sizeof(expected), "%s", value);
    int actual_result = my_snprintf(actual, sizeof(actual), "%s", value);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_truncated_buffer)
{
    char expected[5];
    char actual[5];

    int expected_result = standard_snprintf(expected, sizeof(expected), "%s", "abcdefgh");
    int actual_result = my_snprintf(actual, sizeof(actual), "%s", "abcdefgh");

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_one_char_buffer)
{
    char expected[1];
    char actual[1];

    int expected_result = standard_snprintf(expected, sizeof(expected), "%d", 12345);
    int actual_result = my_snprintf(actual, sizeof(actual), "%d", 12345);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

START_TEST(test_zero_size)
{
    int expected_result = snprintf(NULL, 0, "%lld %llx %s", 123456789LL, 0xABCDEFULL, "test");
    int actual_result = my_snprintf(NULL, 0, "%lld %llx %s", 123456789LL, 0xABCDEFULL, "test");

    ck_assert_int_eq(actual_result, expected_result);
}
END_TEST

START_TEST(test_mixed)
{
    char expected[BUFFER_SIZE];
    char actual[BUFFER_SIZE];

    short hd = -12;
    long ld = 123456L;
    unsigned long long llx = 0xABCDEFULL;
    const char *str = "test";

    int expected_result = snprintf(expected, sizeof(expected), "%hd %ld %llx %s", hd, ld, llx, str);
    int actual_result = my_snprintf(actual, sizeof(actual), "%hd %ld %llx %s", hd, ld, llx, str);

    ck_assert_int_eq(actual_result, expected_result);
    ck_assert_str_eq(actual, expected);
}
END_TEST

Suite *my_snprintf_suite(void)
{
    Suite *suite = suite_create("my_snprintf");
    TCase *test_case = tcase_create("core");

    tcase_add_test(test_case, test_c);
    tcase_add_test(test_case, test_hd);
    tcase_add_test(test_case, test_d);
    tcase_add_test(test_case, test_ld);
    tcase_add_test(test_case, test_lld);
    tcase_add_test(test_case, test_hi);
    tcase_add_test(test_case, test_i);
    tcase_add_test(test_case, test_li);
    tcase_add_test(test_case, test_lli);
    tcase_add_test(test_case, test_hx);
    tcase_add_test(test_case, test_x);
    tcase_add_test(test_case, test_lx);
    tcase_add_test(test_case, test_llx);
    tcase_add_test(test_case, test_ho);
    tcase_add_test(test_case, test_o);
    tcase_add_test(test_case, test_lo);
    tcase_add_test(test_case, test_llo);
    tcase_add_test(test_case, test_s);
    tcase_add_test(test_case, test_truncated_buffer);
    tcase_add_test(test_case, test_one_char_buffer);
    tcase_add_test(test_case, test_zero_size);
    tcase_add_test(test_case, test_mixed);

    suite_add_tcase(suite, test_case);

    return suite;
}
