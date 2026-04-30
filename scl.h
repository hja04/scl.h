/* IN PROGRESS - NOT COMPLETE

LICENSE:

This is free and unencumbered software released into the public domain.

Anyone is free to copy, modify, publish, use, compile, sell, or
distribute this software, either in source code form or as a compiled
binary, for any purpose, commercial or non-commercial, and by any
means.

In jurisdictions that recognize copyright laws, the author or authors
of this software dedicate any and all copyright interest in the
software to the public domain. We make this dedication for the benefit
of the public at large and to the detriment of our heirs and
successors. We intend this dedication to be an overt act of
relinquishment in perpetuity of all present and future rights to this
software under copyright law.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR
OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
OTHER DEALINGS IN THE SOFTWARE.

For more information, please refer to <https://unlicense.org/>
 */

#if !defined(SCL_H)
#define SCL_H (1)

// TODO(hja): make this as compatible with C89 as possible

#if defined(SCL_DONT_INCLUDE_STDINT)
// user must declare the stdint.h types themselves
#else
#include <stdint.h>
#endif

#if !defined(SCL_MAX_IDENTIFIER_OR_STRING_LENGTH)
#define SCL_MAX_IDENTIFIER_OR_STRING_LENGTH (256)
#endif

#define SCL_LIT_CSTR(cstr) ("" cstr ""), (sizeof(cstr) - 1)

typedef enum scl_token_type scl_token_type;
enum scl_token_type
{
    SCL_TOKEN_EOF = 256,
    SCL_TOKEN_IDENTIFIER,
    SCL_TOKEN_NUMBER,
    SCL_TOKEN_BOOLEAN,
    SCL_TOKEN_STRING,
};

typedef struct scl_token scl_token;
struct scl_token
{
    int pos;
    int size;
    scl_token_type type;
};

typedef enum scl_error_type scl_error_type;
enum scl_error_type
{
    SCL_ERROR_MISSING_TERMINATOR = 1
};

typedef struct scl_context scl_context;
struct scl_context
{
    char *source;
    int length;
    int at;
    scl_error_type error;
    int in_object_or_array;
};

int scl_is_alpha(char c);
int scl_is_digit(char c);

uint8_t scl_uint8_from_string(char *string, int length);
uint16_t scl_uint16_from_string(char *string, int length);
uint32_t scl_uint32_from_string(char *string, int length);
uint64_t scl_uint64_from_string(char *string, int length);

int8_t scl_int8_from_string(char *string, int length);
int16_t scl_int16_from_string(char *string, int length);
int32_t scl_int32_from_string(char *string, int length);
int64_t scl_int64_from_string(char *string, int length);

int scl_eat_whitespace(char *string, int length, int at);
int scl_parse_identifier(char *string, int length, int at);
int scl_parse_number(char *string, int length, int at);
int scl_parse_string(char *string, int length, int at);
int scl_parse_boolean(char *string, int length, int at);
scl_token scl_get_token(char *string, int length, int *at);
scl_context scl_make_context(char *source, int length);
int scl_eof(scl_context ctx);
int scl_error(scl_context ctx);
// TODO(hja): do i want this?
void scl_set_error(scl_context *ctx, scl_error_type type);

int scl_string_equals(char *a, int a_length, char *b, int b_length);

// NOTE(hja): there should be two different types of functions, expect and extract.
// use expect to check if the next token is an identifier, value, object etc. and use extract to get that value.
// expect functions should rollback, and the extract functions should consume.

int scl_expect_identifier(scl_context ctx);
int scl_expect_assignment(scl_context ctx);
int scl_expect_number(scl_context ctx);
int scl_expect_boolean(scl_context ctx);
int scl_expect_string(scl_context ctx);
int scl_expect_object(scl_context ctx);
int scl_expect_number_array(scl_context ctx);
int scl_expect_string_array(scl_context ctx);
int scl_expect_boolean_array(scl_context ctx);
int scl_expect_object_array(scl_context ctx);
int scl_expect_array_array(scl_context ctx);
int scl_expect_array(scl_context ctx);
int scl_expect_value(scl_context ctx);
int scl_expect_variable_lhs(scl_context ctx);
int scl_expect_variable(scl_context ctx);
int scl_expect_terminated_variable(scl_context ctx);
int scl_expect_terminator(scl_context ctx);
int scl_expect_seperator(scl_context ctx);
int scl_expect_left_curly_brace(scl_context ctx);
int scl_expect_right_curly_brace(scl_context ctx);
int scl_expect_left_square_brace(scl_context ctx);
int scl_expect_right_square_brace(scl_context ctx);

void scl_skip_token(scl_context *ctx);

// NOTE(hja): the return value is exactly like snprintf, if it cant copy the entire identifer, it wont change the value of ctx->at
int scl_extract_identifier(scl_context *ctx, char *dest, int length);
int scl_extract_string(scl_context *ctx, char *dest, int length);

uint8_t scl_extract_uint8(scl_context *ctx);
uint16_t scl_extract_uint16(scl_context *ctx);
uint32_t scl_extract_uint32(scl_context *ctx);
uint64_t scl_extract_uint64(scl_context *ctx);

int8_t scl_extract_int8(scl_context *ctx);
int16_t scl_extract_int16(scl_context *ctx);
int32_t scl_extract_int32(scl_context *ctx);
int64_t scl_extract_int64(scl_context *ctx);

float scl_extract_float32(scl_context *ctx);
double scl_extract_float64(scl_context *ctx);

_Bool scl_extract_boolean(scl_context *ctx);

#define SCL_GLUE_(x, y) x ## y
#define SCL_GLUE(x, y) SCL_GLUE_(x, y)

// NOTE(hja): the __VA_ARGS__ it takes are actually two arguments, the first one is a char* pointing to an buffer of char's and the second one is the length of that buffer.
// the reason for using __VA_ARGS__ is so that we can the SCL_LIT_STR macro without messing up the SCL_VARIABLE macro.
#define SCL_VARIABLE(ctx, ...) for (int SCL_GLUE(scl__at, __LINE__) = 0, SCL_GLUE(scl__is_identifier_matching, __LINE__) = ((((ctx)->in_object_or_array) ? scl_expect_seperated_variable(*(ctx)) : scl_expect_terminated_variable(*(ctx))) ? (ctx)->at = scl_eat_whitespace((ctx)->source, (ctx)->length, (ctx)->at), SCL_GLUE(scl__at, __LINE__) = scl_parse_identifier((ctx)->source, (ctx)->length, (ctx)->at), ((scl_string_equals(__VA_ARGS__, (ctx)->source + (ctx)->at, SCL_GLUE(scl__at, __LINE__) - (ctx)->at)) ? scl_skip_token((ctx)), scl_skip_token((ctx)), 1 : 0) : 0); SCL_GLUE(scl__is_identifier_matching, __LINE__) != 0; scl_skip_token((ctx)), SCL_GLUE(scl__is_identifier_matching, __LINE__) = 0)

// #define SCL_OBJECT_FOREACH(ctx) for (int SCL_GLUE(scl__is_object, __LINE__) = ((scl_expect_object(*(ctx))) ? (scl_skip_token((ctx)), 1) : 0); (SCL_GLUE(scl__is_object, __LINE__) && !scl_eof(*(ctx))); scl_skip_token((ctx)))

#if 0

int result = scl_expect_object();
if (result)
{
    scl_skip_token();

    for (int end = at + result; at < end;)
    {

        user code goes in here


    } if seperator scl_skip_token
        else if square bracket scl_skip_token
        if at hasnt changed then break out cuz we didnt find anything

    scl_skip_token();
}

#endif

#define SCL_ARRAY(ctx, index) for (int index = 0, int SCL_GLUE(scl__is_array, __LINE__) = ((scl_expect_array(*(ctx)).ok) ? (scl_skip_token((ctx)), 1) : 0); SCL_GLUE(scl__is_array, __LINE__) && !scl_eof(*(ctx))); ++index, scl_skip_token((ctx))

//
//
//

#if defined(SCL_IMPLEMENTATION)

int
scl_is_alpha(char c)
{
    return (((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z')));
}

int
scl_is_digit(char c)
{
    return ((c >= '0') && (c <= '9'));
}

int
scl_is_alphanumeric(char c)
{
    return (scl_is_alpha(c) || scl_is_digit(c));
}

int
scl_is_whitespace(char c)
{
    return ((c == ' ') ||
            (c == '\r') ||
            (c == '\n') ||
            (c == '\t'));
}

uint64_t
scl_uint64_from_string(char *string, int length)
{
    // TODO(hja): error handling
    uint64_t result = 0;
    uint64_t tens = 1;
    for (int i = length - 1; i >= 0; --i)
    {
        result += (string[i] - '0') * tens;
        tens *= 10;
    }
    return result;
}

int32_t
scl_int32_from_string(char *string, int length)
{
    // TODO(hja): error handling (bounds checking)
    int string_without_prefixes = 0;
    if ((string[0] == '-') || (string[0] == '+'))
    {
        string_without_prefixes++;
    }

    int32_t result = 0;
    uint32_t tens = 1;
    for (int i = length - 1; i >= string_without_prefixes; --i)
    {
        result += (string[i] - '0') * tens;
        tens *= 10;
    }

    if (string[0] == '-')
    {
        result = 0 - result;
    }

    return result;
}

int64_t
scl_int64_from_string(char *string, int length)
{
    // TODO(hja): error handling (bounds checking)
    int string_without_prefixes = 0;
    if ((string[0] == '-') || (string[0] == '+'))
    {
        string_without_prefixes++;
    }

    int64_t result = 0;
    uint64_t tens = 1;
    for (int i = length - 1; i >= string_without_prefixes; --i)
    {
        result += (string[i] - '0') * tens;
        tens *= 10;
    }

    if (string[0] == '-')
    {
        result = 0 - result;
    }

    return result;
}

int
scl_eat_whitespace(char *string, int length, int at)
{
    // TODO(hja): bounds checking
    while (at < length && scl_is_whitespace(string[at]))
    {
        at += 1;
    }
    return at;
}

int
scl_parse_identifier(char *string, int length, int at)
{
    // TODO(hja): bounds checking
    while (at < length && (scl_is_alpha(string[at]) || string[at] == '_'))
    {
        at += 1;
    }
    return at;
}

int
scl_parse_number(char *string, int length, int at)
{
    // TODO(hja): bounds checking
    int is_integer = (string[at] == '+') || (string[at] == '-');
    if (is_integer)
    {
        at += 1;
    }

    while (at < length && scl_is_digit(string[at]))
    {
        at += 1;
    }

    return at;
}

int
scl_parse_string(char *string, int length, int at)
{
    // TODO(hja): bounds checking
    if (string[at] == '"')
    {
        at++;
        while (at < length && (string[at] != '"'))
        {
            if (string[at] == '\\')
            {
                // TODO(hja): handle escaped characters
            }

            at += 1;
        }
        at++;
    }
    return at;
}

int
scl_parse_boolean(char *string, int length, int at)
{
    // TODO(hja): bounds checking
    int old_at = at;
    if (string[at] == 't')
    {
        at++;
        if (string[at] == 'r')
        {
            at++;
            if (string[at] == 'u')
            {
                at++;
                if (string[at] == 'e')
                {
                    at++;
                }
            }
        }
    }
    else if (string[at] == 'f')
    {
        at++;
        if (string[at] == 'a')
        {
            at++;
            if (string[at] == 'l')
            {
                at++;
                if (string[at] == 's')
                {
                    at++;
                    if (string[at] == 'e')
                    {
                        at++;
                    }
                }
            }
        }
    }
    else
    {
        old_at = at;
    }

    return at;
}

scl_token
scl_get_token(char *string, int length, int *at)
{
    scl_token result;
    result.size = 1;
    result.type = 0;

    if (*at >= length)
    {
        result.pos = 0;
        result.size = 0;
        result.type = SCL_TOKEN_EOF;
    }

    *at = scl_eat_whitespace(string, length, *at);

    // TODO(hja): ignore comments
    while (*at < length)
    {
        result.pos = *at;
        char c = string[*at];
        *at += 1;
        switch (c)
        {
        case '=': { result.type = '='; } break;
        case ',': { result.type = ','; } break;
        case ';': { result.type = ';'; } break;
        case '{': { result.type = '{'; } break;
        case '}': { result.type = '}'; } break;
        case '[': { result.type = '['; } break;
        case ']': { result.type = ']'; } break;
        case '"': {
            // TODO(hja): error handling
            *at -= 1;
            *at = scl_parse_string(string, length, *at);
            result.pos++; // skip the opening "
            result.size = *at - result.pos - 1; // skip the closing "
            result.type = SCL_TOKEN_STRING;
        } break;
        default:
        {
            if (scl_is_alpha(c) || c == '_')
            {
                if (c == 't' || c == 'f')
                {
                    *at -= 1;
                    int new_at = scl_parse_boolean(string, length, *at);
                    if (scl_string_equals(string + *at, new_at - *at, SCL_LIT_CSTR("true")))
                    {
                        *at = new_at;
                        result.size = *at - result.pos;
                        result.type = SCL_TOKEN_BOOLEAN;
                    }
                    else if (scl_string_equals(string + *at, new_at - *at, SCL_LIT_CSTR("false")))
                    {
                        *at = new_at;
                        result.size = *at - result.pos;
                        result.type = SCL_TOKEN_BOOLEAN;
                    }
                    else
                    {
                        *at = scl_parse_identifier(string, length, *at);
                        result.size = *at - result.pos;
                        result.type = SCL_TOKEN_IDENTIFIER;
                    }
                }
                else
                {
                    *at = scl_parse_identifier(string, length, *at);
                    result.size = *at - result.pos;
                    result.type = SCL_TOKEN_IDENTIFIER;
                }
            }
            else if (scl_is_digit(c) || c == '+' || c == '-')
            {
                at = scl_parse_number(string, length, *at);
                result.size = *at - result.pos;
                result.type = SCL_TOKEN_NUMBER;
            }
        };
        }
        break;
    }

    return result;
}

scl_context
scl_make_context(char *source, int length)
{
    scl_context result;
    result.source = source;
    result.length = length;
    result.at = 0;
    result.in_object_or_array = 0;
    result.error = 0;
    return result;
}

int
scl_eof(scl_context ctx)
{
    return (ctx.at >= ctx.length);
}

int
scl_error(scl_context ctx)
{
    // TODO(hja): implement this
    return ctx.error;
}

void
scl_set_error(scl_context *ctx, scl_error_type type)
{
    ctx->error = type;
}

int
scl_string_equals(char *a, int a_length, char *b, int b_length)
{
    if (a_length != b_length)
    {
        return 0;
    }
    for (int i = 0; i < a_length; ++i)
    {
        if (a[i] != b[i])
        {
            return 0;
        }
    }
    return 1;
}

int
scl_expect_identifier(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == SCL_TOKEN_IDENTIFIER);
}

int
scl_expect_assignment(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == '=');
}

int
scl_expect_number(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == SCL_TOKEN_NUMBER);
}

int
scl_expect_boolean(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == SCL_TOKEN_BOOLEAN);
}

int
scl_expect_string(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == SCL_TOKEN_STRING);
}

int
scl_expect_object(scl_context ctx)
{
    int result = 0;

    if (scl_expect_left_curly_brace(ctx))
    {
        scl_skip_token(&ctx);
        result++;

        int found_variable = 0;
        do
        {
            if (scl_expect_identifier(ctx))
            {
                scl_skip_token(&ctx);
                result++;
                if (scl_expect_assignment(ctx))
                {
                    scl_skip_token(&ctx);
                    result++;
                    int value = scl_expect_value(ctx);
                    if (value)
                    {
                        for (int i = 0; i < value; ++i)
                        {
                            scl_skip_token(&ctx);
                        }
                        result += value;
                        if (scl_expect_seperator(ctx))
                        {
                            scl_skip_token(&ctx);
                            result++;
                            found_variable = 1;
                        }
                        else if (scl_expect_right_curly_brace(ctx))
                        {
                            result++;
                            return result;
                        }
                        else
                        {
                            result = 0;
                            // TODO(hja): error handling
                            return result;
                        }
                    }
                }
            }
            else
            {
                if (scl_expect_right_curly_brace(ctx))
                {
                    result++;
                    return result;
                }
                else
                {
                    // TODO(hja): error handling
                    return result;
                }
            }
        } while (found_variable);
    }
    return result;
}

int
scl_expect_array(scl_context ctx)
{
    int is_number_array = scl_expect_number_array(ctx);
    if (is_number_array)
    {
        return is_number_array;
    }

    int is_string_array = scl_expect_string_array(ctx);
    if (is_string_array)
    {
        return is_string_array;
    }

    int is_boolean_array = scl_expect_boolean_array(ctx);
    if (is_boolean_array)
    {
        return is_boolean_array;
    }

    int is_object_array = scl_expect_object_array(ctx);
    if (is_object_array)
    {
        return is_object_array;
    }

    int is_array_array = scl_expect_array_array(ctx);
    if (is_array_array)
    {
        return is_array_array;
    }

    return 0;
}

int
scl_expect_number_array(scl_context ctx)
{
    // TODO(hja): error handling
    int result = 0;

    if (scl_expect_left_square_brace(ctx))
    {
        scl_skip_token(&ctx);
        while (scl_expect_number(ctx))
        {
            scl_skip_token(&ctx);
            result++;
            // TODO(hja): fix , seperator handling
            if (scl_expect_seperator(ctx))
            {
                scl_skip_token(&ctx);
                result += 1;
            }
            else if (scl_expect_right_square_brace(ctx))
            {
                return result;
            }
            else
            {
                // TODO(hja): error handling
                return 0;
            }
        }

        if (!scl_expect_right_square_brace(ctx))
        {
            result = 0;
        }
    }

    return result;
}

int
scl_expect_string_array(scl_context ctx)
{
    // TODO(hja): error handling
    int result = 0;

    if (scl_expect_left_square_brace(ctx))
    {
        scl_skip_token(&ctx);
        while (scl_expect_string(ctx))
        {
            scl_skip_token(&ctx);
            result += 1;
            // TODO(hja): fix , seperator handling
            if (scl_expect_seperator(ctx))
            {
                scl_skip_token(&ctx);
                result += 1;
            }
            else if (scl_expect_right_square_brace(ctx))
            {
                return result;
            }
            else
            {
                // TODO(hja): error handling
                return 0;
            }
        }

        if (!scl_expect_right_square_brace(ctx))
        {
            return 0;
        }
    }

    return result;
}

int
scl_expect_boolean_array(scl_context ctx)
{
    // TODO(hja): error handling
    int result = 0;

    if (scl_expect_left_square_brace(ctx))
    {
        scl_skip_token(&ctx);
        while (scl_expect_boolean(ctx))
        {
            scl_skip_token(&ctx);
            result += 1;
            // TODO(hja): fix , seperator handling
            if (scl_expect_seperator(ctx))
            {
                scl_skip_token(&ctx);
                result += 1;
            }
            else if (scl_expect_right_square_brace(ctx))
            {
                return result;
            }
            else
            {
                // TODO(hja): error handling
                return 0;
            }
        }

        if (!scl_expect_right_square_brace(ctx))
        {
            return 0;
        }
    }

    return result;
}

int
scl_expect_object_array(scl_context ctx)
{
    // TODO(hja): error handling
    int result = 0;

    if (scl_expect_left_square_brace(ctx))
    {
        scl_skip_token(&ctx);
        result++;
        int value = scl_expect_object(ctx);
        while (value)
        {
            for (int i = 0; i < value; ++i)
            {
                scl_skip_token(&ctx);
            }
            result += value;
            if (scl_expect_seperator(ctx))
            {
                scl_skip_token(&ctx);
                result++;
            }
            else if (scl_expect_right_square_brace(ctx))
            {
                result++;
                return result;
            }
            else
            {
                // TODO(hja): error handling
                return 0;
            }
            value = scl_expect_object(ctx);
        }

        if (!scl_expect_right_square_brace(ctx))
        {
            return 0;
        }
    }

    return result;
}

int
scl_expect_array_array(scl_context ctx)
{
    // TODO(hja): error handling
    int result = 0;

    if (scl_expect_left_square_brace(ctx))
    {
        scl_skip_token(&ctx);
        int value = scl_expect_array(ctx);
        while (value)
        {
            scl_skip_token(&ctx);
            result += 1;
            // TODO(hja): fix , seperator handling
            if (scl_expect_seperator(ctx))
            {
                scl_skip_token(&ctx);
                result += 1;
            }
            else if (scl_expect_right_square_brace(ctx))
            {
                return result;
            }
            else
            {
                // TODO(hja): error handling
                return 0;
            }
            value = scl_expect_array(ctx);
        }

        if (!scl_expect_right_square_brace(ctx))
        {
            return 0;
        }
    }

    return result;
}

int
scl_get_array_count(scl_context ctx)
{
    // TODO(hja): error handling
    int count = 0;
    if (scl_expect_left_square_brace(ctx))
    {
        scl_skip_token(&ctx);
        int value = scl_expect_value(ctx);
        while (value)
        {
            for (int i = 0; i < value; ++i)
            {
                scl_skip_token(&ctx);
            }

            ++count;

            if (scl_expect_seperator(ctx))
            {
                scl_skip_token(&ctx);
            }
            else if (scl_expect_right_square_brace(ctx))
            {
                return count;
            }
            else
            {
                // TODO(hja): error handling, is -1 a better return value? (no.)
                return 0;
            }

            value = scl_expect_value(ctx);
        }

        if (scl_expect_right_square_brace(ctx))
        {
            return count;
        }
    }

    return count;
}

int
scl_array_extract_int32(scl_context *ctx)
{
    int result = scl_extract_int32(ctx);

    if (scl_expect_seperator(*ctx))
    {
        scl_skip_token(ctx);
    }

    return result;
}

int
scl_expect_value(scl_context ctx)
{
    int result = 0;

    if (scl_expect_number(ctx) || scl_expect_boolean(ctx) || scl_expect_string(ctx))
    {
        result = 1;
        return result;
    }

    int expect_object_result = scl_expect_object(ctx);
    if (expect_object_result)
    {
        result = expect_object_result;
    }

    int expect_array_result = scl_expect_array(ctx);
    if (expect_array_result)
    {
        result = expect_array_result;
    }

    return result;
}

int
scl_expect_variable_lhs(scl_context ctx)
{
    if (scl_expect_identifier(ctx))
    {
        scl_skip_token(&ctx);
        if (scl_expect_assignment(ctx))
        {
            return 1;
        }
    }
    return 0;
}

int
scl_expect_variable(scl_context ctx)
{
    if (scl_expect_variable_lhs(ctx))
    {
        scl_skip_token(&ctx);
        scl_skip_token(&ctx);
        int result = scl_expect_value(ctx);
        if (result)
        {
            return 1;
        }
    }
    return 0;
}

int
scl_expect_seperated_variable(scl_context ctx)
{
    if (scl_expect_variable_lhs(ctx))
    {
        scl_skip_token(&ctx);
        scl_skip_token(&ctx);
        int result = scl_expect_value(ctx);
        if (result)
        {
            for (int i = 0; i < result; ++i)
            {
                scl_skip_token(&ctx);
            }
            if (ctx.in_object_or_array)
            {
                if (scl_expect_seperator(ctx))
                {
                    return 1;
                }
                else if (scl_expect_right_square_brace(ctx) || scl_expect_right_curly_brace(ctx))
                {
                    return 1;
                }
                else
                {
                    return 0;
                }
            }
            else
            {
                if (scl_expect_seperator(ctx))
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int
scl_expect_terminated_variable(scl_context ctx)
{
    if (scl_expect_variable_lhs(ctx))
    {
        scl_skip_token(&ctx);
        scl_skip_token(&ctx);
        int result = scl_expect_value(ctx);
        if (result)
        {
            for (int i = 0; i < result; ++i)
            {
                scl_skip_token(&ctx);
            }
            if (scl_expect_terminator(ctx))
            {
                return 1;
            }
        }
    }
    return 0;
}

int
scl_expect_terminator(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == ';');
}

int
scl_expect_seperator(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == ',');
}

int
scl_expect_left_curly_brace(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == '{');
}

int
scl_expect_right_curly_brace(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == '}');
}

int
scl_expect_left_square_brace(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == '[');
}

int
scl_expect_right_square_brace(scl_context ctx)
{
    scl_token result = scl_get_token(ctx.source, ctx.length, &ctx.at);
    return (result.type == ']');
}

void
scl_skip_token(scl_context *ctx)
{
    (void)scl_get_token(ctx->source, ctx->length, &ctx->at);
}

int
scl_extract_identifier(scl_context *ctx, char *dest, int length)
{
    int bytes_written = 0;
    int temp_at = ctx->at;
    scl_token token = scl_get_token(ctx->source, ctx->length, &temp_at);

    if (token.type != SCL_TOKEN_IDENTIFIER)
    {
        // TODO(hja): handle error, this is not the type you asked for
        return 0;
    }

    if (dest == 0)
    {
        bytes_written = token.size;
        return bytes_written;
    }

    if (length < token.size)
    {
        bytes_written = token.size - length;
        return bytes_written;
    }

    for (int i = 0; i < token.size; ++i)
    {
        dest[i] = ctx->source[token.pos + i];
        bytes_written++;
    }

    ctx->at = temp_at;

    return bytes_written;
}

int
scl_extract_string(scl_context *ctx, char *dest, int length)
{
    int bytes_written = 0;
    int temp_at = ctx->at;
    scl_token token = scl_get_token(ctx->source, ctx->length, &temp_at);

    if (token.type != SCL_TOKEN_STRING)
    {
        // TODO(hja): handle error, this is not the type you asked for
        return 0;
    }

    if (dest == 0)
    {
        bytes_written = token.size;
        return bytes_written;
    }

    if (length < token.size)
    {
        bytes_written = token.size - length;
        return bytes_written;
    }

    for (int i = 0; i < token.size; ++i)
    {
        dest[i] = ctx->source[token.pos + i];
        bytes_written++;
    }

    ctx->at = temp_at;

    return bytes_written;
}

uint8_t scl_extract_uint8(scl_context *ctx);
uint16_t scl_extract_uint16(scl_context *ctx);
uint32_t scl_extract_uint32(scl_context *ctx);
uint64_t scl_extract_uint64(scl_context *ctx);

int8_t scl_extract_int8(scl_context *ctx);

int16_t scl_extract_int16(scl_context *ctx);

int32_t scl_extract_int32(scl_context *ctx)
{
    scl_token token = scl_get_token(ctx->source, ctx->length, &ctx->at);
    if (token.type != SCL_TOKEN_NUMBER)
    {
        // TODO(hja): handle error, this is not the type you asked for
        return 0;
    }
    int32_t result = scl_int64_from_string(ctx->source + token.pos, token.size);
    return result;
}

int64_t scl_extract_int64(scl_context *ctx)
{
    scl_token token = scl_get_token(ctx->source, ctx->length, &ctx->at);
    if (token.type != SCL_TOKEN_NUMBER)
    {
        // TODO(hja): handle error, this is not the type you asked for
        return 0;
    }
    int64_t result = scl_int64_from_string(ctx->source + token.pos, token.size);
    return result;
}

float scl_extract_float32(scl_context *ctx);
double scl_extract_float64(scl_context *ctx);

_Bool
scl_extract_boolean(scl_context *ctx)
{
    scl_token token = scl_get_token(ctx->source, ctx->length, &ctx->at);
    if (token.type != SCL_TOKEN_BOOLEAN)
    {
        // TODO(hja): handle error, this is not the type you asked for
        return 0;
    }

    if (scl_string_equals(ctx->source + token.pos, token.size, SCL_LIT_CSTR("false")))
    {
        return 0;
    }
    else if (scl_string_equals(ctx->source + token.pos, token.size, SCL_LIT_CSTR("true")))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

#endif /* defined(SCL_IMPLEMENTATION) */
#endif /* !defined(SCL_H) */
