#include <limits.h>
#include <stdarg.h>
#include <stddef.h>

#include "my_snprintf.h"

typedef enum
{
    LEN_NONE,
    LEN_H,
    LEN_L,
    LEN_LL
} len_modifier_t;

typedef struct
{
    char *buffer;
    size_t size;
    size_t written;
} output_t;

static void put_char(output_t *out, char ch)
{
    if (out->size > 0 && out->written < out->size - 1)
        out->buffer[out->written] = ch;

    out->written++;
}

static void put_unsigned(output_t *out, unsigned long long num, int base)
{
    char *digits = "0123456789abcdef";
    char temp[sizeof(unsigned long long) * CHAR_BIT];
    size_t count = 0;

    if (num == 0ULL)
        temp[count++] = '0';

    while (num > 0)
    {
        temp[count++] = digits[num % base];
        num /= base;
    }

    while (count != 0)
    {
        put_char(out, temp[--count]);
    }
}

static void put_int(output_t *out, long long num)
{
    unsigned long long u_num;

    if (num < 0LL)
    {
        put_char(out, '-');
        u_num = 0ULL - num;
    }
    else
    {
        u_num = num;
    }

    put_unsigned(out, u_num, 10);
}

static void put_string(output_t *out, const char *str)
{
    if (!str)
    {
        put_string(out, "(none)");
        return;
    }

    for (const char *ch = str; *ch != '\0'; ch++)
        put_char(out, *ch);
}

static len_modifier_t read_modifier(const char *format, size_t *pos)
{
    if (format[*pos] == 'l')
    {
        (*pos)++;
        if (format[*pos] == 'l')
        {
            (*pos)++;
            return LEN_LL;
        }

        return LEN_L;
    }

    if (format[*pos] == 'h')
    {
        (*pos)++;
        return LEN_H;
    }

    return LEN_NONE;
}

static long long get_int(va_list *args, len_modifier_t len_modifier)
{
    switch (len_modifier)
    {
        case LEN_H:
            return (short)va_arg(*args, int);
        case LEN_L:
            return va_arg(*args, long);
        case LEN_LL:
            return va_arg(*args, long long);
        default:
            return va_arg(*args, int);
    }
}

static unsigned long long get_unsingned(va_list *args, len_modifier_t len_modifier)
{
    switch (len_modifier)
    {
        case LEN_H:
#if USHRT_MAX <= INT_MAX
            return (unsigned short)va_arg(*args, int);
#else
            return (unsigned short)va_arg(*args, unsigned int);
#endif
        case LEN_L:
            return va_arg(*args, unsigned long);
        case LEN_LL:
            return va_arg(*args, unsigned long long);
        default:
            return va_arg(*args, unsigned int);
    }
}

int my_snprintf(char *restrict str, size_t size, const char *restrict format, ...)
{
    output_t out = { str, size, 0 };

    va_list args;
    va_start(args, format);

    for (size_t i = 0; format[i] != '\0'; i++)
    {
        if (format[i] != '%')
        {
            put_char(&out, format[i]);
            continue;
        }

        size_t modifier_start = i++;
        len_modifier_t len_modifier = read_modifier(format, &i);

        switch (format[i])
        {
            case 'c':
                if (len_modifier != LEN_NONE)
                {
                    put_char(&out, '%');
                    i = modifier_start;
                }
                else
                {
                    put_char(&out, va_arg(args, int));
                }
                break;
            case 'd':
            case 'i':
                put_int(&out, get_int(&args, len_modifier));
                break;
            case 'x':
                put_unsigned(&out, get_unsingned(&args, len_modifier), 16);
                break;
            case 'o':
                put_unsigned(&out, get_unsingned(&args, len_modifier), 8);
                break;
            case 's':
                if (len_modifier != LEN_NONE)
                {
                    put_char(&out, '%');
                    i = modifier_start;
                }
                else
                {
                    put_string(&out, va_arg(args, char *));
                }
                break;
            case '%':
                if (len_modifier != LEN_NONE)
                    i = modifier_start;

                put_char(&out, '%');
                break;
            default:
                put_char(&out, '%');
                i = modifier_start;
        }
    }

    va_end(args);

    if (size)
        str[(out.written < out.size) ? (out.written) : (out.size - 1)] = '\0';

    return out.written;
}
