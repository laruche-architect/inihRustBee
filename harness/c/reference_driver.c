/* The reference's driver: « reference <leaf> [cases [answers]] » reads a file of cases (/cases/cases) and writes a
   file of answers (/answers/answers), one answer per case.
   It holds the ORIGINAL whole (reference/ini.c is included as it is, so that its internal functions are reached
   here) and says, leaf by leaf, what the input is and what the answer is: port/LEAVES.md says the same in words.
   Every leaf is a total function: it refuses no input.

   Framing (the judge's): cases « <u32 length><bytes> »…, answers « <u32 index><u8 status><u32 length><bytes> »…,
   little-endian; status 0 with the answer, or 1, a refusal, with nothing. */

/* The default build of inih: these are ini.h's own values, said here so that a flag on the command line cannot
   change what the port is held to. */
#define INI_ALLOW_MULTILINE 1
#define INI_ALLOW_BOM 1
#define INI_ALLOW_INLINE_COMMENTS 1
#define INI_START_COMMENT_PREFIXES ";#"
#define INI_INLINE_COMMENT_PREFIXES ";"
#define INI_USE_STACK 1
#define INI_MAX_LINE 200
#define INI_MAX_SECTION 50
#define INI_MAX_NAME 50
#define INI_STOP_ON_FIRST_ERROR 0
#define INI_CALL_HANDLER_ON_NEW_SECTION 0
#define INI_ALLOW_NO_VALUE 0
#define INI_HANDLER_LINENO 0
#include "../../reference/ini.c"

#include <stdlib.h>

typedef struct {
    unsigned char *bytes;
    size_t length, room;
} answer;

static void put(answer *a, const void *bytes, size_t n)
{
    if (n > a->room - a->length)
        exit(4); /* an answer longer than the driver's room: the driver is wrong, never the case */
    memcpy(a->bytes + a->length, bytes, n);
    a->length += n;
}

static void put_byte(answer *a, unsigned byte)
{
    unsigned char b = (unsigned char)byte;
    put(a, &b, 1);
}

static void put_u32(answer *a, unsigned long v)
{
    put_byte(a, v & 255), put_byte(a, (v >> 8) & 255), put_byte(a, (v >> 16) & 255), put_byte(a, (v >> 24) & 255);
}

/* The text of a case: its bytes before the first zero byte, ended by one, in a block of exactly that size. */
static char *text_of(const unsigned char *in, size_t n)
{
    size_t length = 0;
    char *text;
    while (length < n && in[length])
        length++;
    text = malloc(length + 1);
    if (!text)
        exit(3);
    if (length)
        memcpy(text, in, length);
    text[length] = '\0';
    return text;
}

static void leaf_lskip(const unsigned char *in, size_t n, answer *out)
{
    char *text = text_of(in, n);
    const char *rest = ini_lskip(text);
    put(out, rest, strlen(rest));
    free(text);
}

static void leaf_rstrip(const unsigned char *in, size_t n, answer *out)
{
    char *text = text_of(in, n);
    ini_rstrip(text, text + strlen(text));
    put(out, text, strlen(text));
    free(text);
}

static void leaf_find_chars_or_comment(const unsigned char *in, size_t n, answer *out)
{
    static const char *const sets[3] = {NULL, "]", "=:"};
    const char *chars = sets[n ? in[0] % 3 : 0];
    char *text = text_of(in + (n ? 1 : 0), n ? n - 1 : 0);
    put_u32(out, (unsigned long)(ini_find_chars_or_comment(text, chars) - text));
    free(text);
}

static void leaf_strncpy0(const unsigned char *in, size_t n, answer *out)
{
    size_t size = 1 + (n ? in[0] % 64 : 0);
    char *text = text_of(in + (n ? 1 : 0), n ? n - 1 : 0);
    char *dest = malloc(size); /* exactly « size » bytes: the sanitizer sees a write beyond */
    if (!dest)
        exit(3);
    ini_strncpy0(dest, text, size);
    put(out, dest, strlen(dest));
    free(dest);
    free(text);
}

static void leaf_read_line(const unsigned char *in, size_t n, answer *out)
{
    int num = n ? in[0] : 0;
    ini_parse_string_ctx ctx;
    char *line = malloc(num > 0 ? (size_t)num : 1);
    if (!line)
        exit(3);
    ctx.ptr = (const char *)(in + (n ? 1 : 0));
    ctx.num_left = n ? n - 1 : 0;
    for (;;) {
        size_t before = ctx.num_left, taken;
        if (ini_reader_string(line, num, &ctx) == NULL)
            break;
        taken = before - ctx.num_left; /* the bytes copied, zero bytes among them */
        put_byte(out, (unsigned)(taken & 255));
        put_byte(out, (unsigned)(taken >> 8));
        put(out, line, taken);
    }
    free(line);
}

typedef struct {
    answer *out;
    unsigned mode;
    unsigned long calls;
} events;

static void put_text(answer *out, const char *text)
{
    size_t length = text ? strlen(text) : 0;
    if (!text || length > 255)
        exit(4); /* the default build never gives a handler NULL, nor more than a line */
    put_byte(out, (unsigned)length);
    put(out, text, length);
}

static int handler(void *user, const char *section, const char *name, const char *value)
{
    events *seen = user;
    put_byte(seen->out, 1);
    put_text(seen->out, section);
    put_text(seen->out, name);
    put_text(seen->out, value);
    seen->calls++;
    return !(seen->mode && seen->calls % seen->mode == 0);
}

static void leaf_parse(const unsigned char *in, size_t n, answer *out)
{
    events seen;
    size_t length = n ? n - 1 : 0;
    char *data = malloc(length ? length : 1); /* exactly the data: a read beyond it is seen by the sanitizer */
    int error;
    if (!data)
        exit(3);
    if (length)
        memcpy(data, in + 1, length);
    seen.out = out;
    seen.mode = n ? in[0] % 4 : 0;
    seen.calls = 0;
    error = ini_parse_string_length(data, length, handler, &seen);
    put_byte(out, 0);
    put_u32(out, (unsigned long)error);
    free(data);
}

static void leaf_parse_string(const unsigned char *in, size_t n, answer *out)
{
    events seen;
    size_t length = n ? n - 1 : 0;
    char *data = malloc(length + 1); /* the string is NUL-terminated: what the C library reads, and no byte more */
    int error;
    if (!data)
        exit(3);
    if (length)
        memcpy(data, in + 1, length);
    data[length] = 0;
    seen.out = out;
    seen.mode = n ? in[0] % 4 : 0;
    seen.calls = 0;
    error = ini_parse_string(data, handler, &seen);
    put_byte(out, 0);
    put_u32(out, (unsigned long)error);
    free(data);
}

typedef void (*leaf_function)(const unsigned char *in, size_t n, answer *out);

static int write_u32(FILE *f, unsigned long v)
{
    unsigned char b[4];
    b[0] = v & 255, b[1] = (v >> 8) & 255, b[2] = (v >> 16) & 255, b[3] = (v >> 24) & 255;
    return fwrite(b, 1, 4, f) == 4;
}

int main(int argc, char **argv)
{
    static const struct { const char *name; leaf_function leaf; } leaves[] = {
        {"lskip", leaf_lskip}, {"rstrip", leaf_rstrip}, {"find_chars_or_comment", leaf_find_chars_or_comment},
        {"strncpy0", leaf_strncpy0}, {"read_line", leaf_read_line}, {"parse", leaf_parse}, {"parse_string", leaf_parse_string}};
    leaf_function leaf = NULL;
    FILE *in, *out;
    unsigned char *cases;
    long size;
    size_t at = 0, i;
    unsigned long index = 0;
    for (i = 0; argc >= 2 && argc <= 4 && i < sizeof leaves / sizeof *leaves; i++)
        if (!strcmp(argv[1], leaves[i].name))
            leaf = leaves[i].leaf;
    if (!leaf)
        return 2;
    in = fopen(argc > 2 ? argv[2] : "/cases/cases", "rb");
    if (!in || fseek(in, 0, SEEK_END) || (size = ftell(in)) < 0 || fseek(in, 0, SEEK_SET))
        return 3;
    cases = malloc((size_t)size + 1);
    if (!cases || fread(cases, 1, (size_t)size, in) != (size_t)size)
        return 3;
    fclose(in);
    out = fopen(argc > 3 ? argv[3] : "/answers/answers", "wb");
    if (!out)
        return 3;
    while (at + 4 <= (size_t)size) {
        unsigned long n = (unsigned long)cases[at] | (unsigned long)cases[at + 1] << 8 |
                          (unsigned long)cases[at + 2] << 16 | (unsigned long)cases[at + 3] << 24;
        unsigned char *given;
        answer a;
        at += 4;
        if (n > (size_t)size - at)
            return 3;
        given = malloc(n ? n : 1);
        a.room = 64 * (size_t)n + 64;
        a.length = 0;
        a.bytes = malloc(a.room);
        if (!given || !a.bytes)
            return 3;
        memcpy(given, cases + at, n);
        leaf(given, n, &a);
        if (!write_u32(out, index++) || fputc(0, out) == EOF || !write_u32(out, a.length) ||
            fwrite(a.bytes, 1, a.length, out) != a.length)
            return 3;
        free(given);
        free(a.bytes);
        at += n;
    }
    free(cases);
    return (at == (size_t)size && fclose(out) == 0) ? 0 : 3;
}
