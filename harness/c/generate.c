/* The generator of cases: « generate <leaf> <count> [cases] », the seed (hexadecimal) on its input; writes /cases/cases
   (the judge's framing: « <u32 length><bytes> »…). For each leaf:
   - FIXED cases, at every draw: the empty input, every constant the original compares with and its neighbours (the
     six white space bytes, the bytes 0x80, 0x85 and 0xA0, the line's, the section's and the name's bounds, the BOM
     whole and cut short), and the quirks a port is likely to miss (zero bytes in a line, lines at and past the
     longest line, what follows them);
   - DRAWN cases, from what an INI text is made of: sections closed and not, pairs with = and :, comments of both
     kinds, continuation lines, empty names and values, spaces of every kind, bytes of every value, zero bytes,
     line ends of both kinds, lines longer than the longest line.
   A wrong leaf that is accepted names a path these cases do not reach: add the case here. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LONGEST = 1024 }; /* the manifest's largest « case_bytes » */

static unsigned long long state[2];

static unsigned long long next(void)
{
    unsigned long long a = state[0], b = state[1];
    state[0] = b;
    a ^= a << 23;
    state[1] = a ^ b ^ (a >> 17) ^ (b >> 26);
    return state[1] + b;
}

static size_t below(size_t n) { return (size_t)(next() % n); }

typedef struct {
    unsigned char bytes[LONGEST];
    size_t length, most;
} text;

static void put(text *t, int byte)
{
    if (t->length < t->most)
        t->bytes[t->length++] = (unsigned char)byte;
}

static void puts_in(text *t, const char *s)
{
    while (*s)
        put(t, *s++);
}

static void spaces(text *t, size_t most)
{
    static const char white[] = " \t\n\v\f\r";
    size_t n = below(most + 1);
    while (n--)
        put(t, below(3) ? ' ' : white[below(sizeof white - 1)]);
}

static void line_spaces(text *t, size_t most) /* white space that does not end the line */
{
    static const char white[] = " \t\v\f\r";
    size_t n = below(most + 1);
    while (n--)
        put(t, below(3) ? ' ' : white[below(sizeof white - 1)]);
}

static void any_byte(text *t)
{
    static const char telling[] = "[]=:;# \t\r\n.\"'\\-_";
    switch (below(10)) {
    case 0: put(t, (int)below(256)); break;
    case 1: put(t, below(2) ? 0x85 : below(2) ? 0xA0 : 0x80 + (int)below(128)); break;
    case 2: case 3: case 4: put(t, telling[below(sizeof telling - 1)]); break;
    case 5: if (below(4) == 0) put(t, 0); else put(t, '0' + (int)below(10)); break;
    default: put(t, 'a' + (int)below(26)); break;
    }
}


static size_t some_length(void) /* short mostly, else around a bound */
{
    static const unsigned bounds[] = {48, 49, 50, 51, 63, 64, 197, 198, 199, 200, 201, 212, 213, 214, 215, 216};
    return below(5) ? below(14) : bounds[below(sizeof bounds / sizeof *bounds)] + below(3);
}

static void filler(text *t, size_t n)
{
    int plain = below(3) != 0;
    while (n--) {
        if (plain || below(8))
            put(t, below(10) ? 'a' + (int)below(26) : ' ');
        else
            any_byte(t);
    }
}

static void ini_line(text *t)
{
    switch (below(12)) {
    case 0: /* a section, closed or not, with something after it or not */
    case 1:
        line_spaces(t, 2);
        put(t, '[');
        filler(t, some_length());
        if (below(5))
            put(t, ']');
        if (below(3) == 0) { line_spaces(t, 2); if (below(2)) put(t, ';'); filler(t, below(6)); }
        break;
    case 2: case 3: case 4: case 5: /* a pair */
        line_spaces(t, below(4) ? 0 : 3);
        filler(t, some_length());
        line_spaces(t, 3);
        if (below(10))
            put(t, below(3) ? '=' : ':');
        line_spaces(t, 3);
        if (below(6) == 0) put(t, ';');
        filler(t, some_length());
        if (below(3) == 0) { if (below(2)) line_spaces(t, 2); put(t, below(5) ? ';' : '#'); filler(t, below(6)); }
        line_spaces(t, 2);
        break;
    case 6: /* a comment */
        line_spaces(t, 2);
        put(t, below(2) ? ';' : '#');
        filler(t, some_length());
        break;
    case 7: /* a continuation */
        put(t, below(2) ? ' ' : '\t');
        line_spaces(t, 3);
        if (below(8) == 0) put(t, below(2) ? '[' : ';');
        filler(t, some_length());
        if (below(3) == 0) { line_spaces(t, 2); put(t, ';'); filler(t, below(4)); }
        break;
    case 8: spaces(t, 4); break;
    case 9: /* a long line, with a zero byte in it or not */
        filler(t, 180 + below(60));
        if (below(2)) put(t, 0);
        filler(t, below(40));
        break;
    default: {
        size_t n = below(16);
        while (n--)
            any_byte(t);
        break;
    }
    }
}

static void ini_text(text *t)
{
    size_t lines = below(4) == 0 ? below(24) : below(7);
    if (below(8) == 0)
        puts_in(t, below(4) ? "\xEF\xBB\xBF" : below(2) ? "\xEF\xBB" : "\xEF");
    while (lines--) {
        ini_line(t);
        if (below(15)) {
            if (below(5) == 0) put(t, '\r');
            put(t, '\n');
        }
    }
}

static void string_case(text *t) /* a short string, of white space and bytes of every kind */
{
    size_t n = below(10) ? below(24) : below(t->most + 1);
    if (below(2)) spaces(t, 5);
    while (n--) {
        if (below(4) == 0) spaces(t, 2); else any_byte(t);
    }
    if (below(2)) spaces(t, 5);
}

static void drawn_lskip(text *t) { string_case(t); }
static void drawn_rstrip(text *t) { string_case(t); }

static void drawn_find(text *t)
{
    put(t, (int)below(256));
    string_case(t);
}

static void drawn_strncpy0(text *t)
{
    size_t size = below(64), n;
    put(t, (int)(size + 64 * below(4)));
    n = below(3) ? below(2 * size + 4) : size + below(3) - (size ? 1 : 0);
    while (n--)
        any_byte(t);
}

static void drawn_read_line(text *t)
{
    size_t lines = below(8);
    put(t, below(3) ? (int)below(24) : below(2) ? (int)below(4) : (int)below(256));
    while (lines--) {
        size_t n = below(6) ? below(30) : below(300);
        while (n--)
            any_byte(t);
        if (below(6))
            put(t, '\n');
    }
}

static void drawn_parse(text *t)
{
    put(t, (int)below(256));
    ini_text(t);
}

static FILE *out;

static void emit(const unsigned char *bytes, size_t n)
{
    unsigned char head[4];
    head[0] = n & 255, head[1] = (n >> 8) & 255, head[2] = (n >> 16) & 255, head[3] = (n >> 24) & 255;
    if (fwrite(head, 1, 4, out) != 4 || fwrite(bytes, 1, n, out) != n)
        exit(3);
}

/* A fixed case: its selector byte if the leaf has one (select >= 0), « before » repeated n times of « a », « after ». */
static int fixed(int select, const char *before, size_t n, const char *after, size_t most, size_t left)
{
    text t;
    if (!left)
        return 0;
    t.length = 0, t.most = most;
    if (select >= 0)
        put(&t, select);
    puts_in(&t, before);
    while (n--)
        put(&t, 'a');
    puts_in(&t, after);
    emit(t.bytes, t.length);
    return 1;
}

static const char *const edges[] = {
    "", " ", "\t", "\n", "\v", "\f", "\r", " \t\n\v\f\r", "a", " a ", "\x85" "a" "\x85", "\xA0" "a" "\xA0", "\x1C" "a" "\x1F",
    ";", " ;", "a;b", "a ;b", "a\t;b", "a #b", "=", ":", "]", "[", "[]", "[a]", "[a", "[a] ;c", "[a ;]", "a=b", "a:b", "a=;b",
    "a= ;b", "a =  b  ", "=b", "a=", " = ", "a", "[s]\nk=v\n more\n\n more again\n", "k=v\n[s]\n x\n", " x\nk=v\n",
    "\xEF\xBB\xBF", "\xEF\xBB\xBF[a]\nb=c\n", "\xEF\xBB\xBF b\n", "k=v\n\xEF\xBB\xBF[a]\n", "\xEF\xBB", "k=v\n ;c\n d ;e\n",
    "k=v\n #c\n [t]\n", "a=1\r\nb=2\r\n", "no\nbad\nk=v\n[\n", "k=v\n[x\n y\n"};

int main(int argc, char **argv)
{
    static const struct {
        const char *name;
        void (*drawn)(text *);
        size_t most; /* the leaf's « case_bytes » */
        int select;  /* the first byte of a fixed case, or -1 */
    } leaves[] = {
        {"lskip", drawn_lskip, 256, -1}, {"rstrip", drawn_rstrip, 256, -1}, {"find_chars_or_comment", drawn_find, 256, 0},
        {"strncpy0", drawn_strncpy0, 256, 0}, {"read_line", drawn_read_line, 600, 8}, {"parse", drawn_parse, LONGEST, 0}, {"parse_string", drawn_parse, LONGEST, 0}};
    char hex[65] = {0};
    unsigned long count, made = 0;
    size_t which = sizeof leaves / sizeof *leaves, i, k, n;

    if (argc < 3 || argc > 4)
        return 2;
    for (i = 0; i < sizeof leaves / sizeof *leaves; i++)
        if (!strcmp(argv[1], leaves[i].name))
            which = i;
    if (which == sizeof leaves / sizeof *leaves)
        return 2;
    count = strtoul(argv[2], NULL, 10);
    if (!count || scanf("%64[0-9a-f]", hex) != 1 || strlen(hex) != 64)
        return 2;
    for (i = 0; i < 4; i++) { /* the whole seed, folded into the state */
        char part[17] = {0};
        memcpy(part, hex + 16 * i, 16);
        state[i & 1] ^= strtoull(part, NULL, 16) + 0x9E3779B97F4A7C15ULL * (i + 1);
    }
    if (!state[0] && !state[1])
        state[0] = 1;
    for (i = 0; i < 20; i++)
        next();
    out = fopen(argc > 3 ? argv[3] : "/cases/cases", "wb");
    if (!out)
        return 3;

    /* The fixed cases. */
    {
        size_t most = leaves[which].most;
        int select = leaves[which].select;
        int is_find = !strcmp(argv[1], "find_chars_or_comment"), is_copy = !strcmp(argv[1], "strncpy0"),
            is_read = !strcmp(argv[1], "read_line"), is_parse = !strcmp(argv[1], "parse") || !strcmp(argv[1], "parse_string");
        emit((const unsigned char *)"", 0), made++;
        for (i = 0; i < sizeof edges / sizeof *edges; i++) {
            if (is_find)
                for (k = 0; k < 3; k++)
                    made += (unsigned long)fixed((int)k, edges[i], 0, "", most, count - made);
            else
                made += (unsigned long)fixed(select, edges[i], 0, "", most, count - made);
        }
        if (is_copy)
            for (k = 0; k < 64; k++)
                for (n = (k > 1 ? k - 2 : 0); n <= k + 2; n++)
                    made += (unsigned long)fixed((int)k, "", n, "", most, count - made);
        else if (is_read)
            for (k = 0; k < 6; k++)
                for (n = (k > 2 ? k - 2 : 0); n <= k + 2; n++) {
                    made += (unsigned long)fixed((int)k, "", n, "\nb\n", most, count - made);
                    made += (unsigned long)fixed((int)k, "", n, "", most, count - made);
                }
        else if (is_parse) {
            /* the line's bound, and what follows a longer line (read 15 bytes at a time, with « strlen ») */
            for (n = 190; n <= 202; n++) {
                made += (unsigned long)fixed(0, "k=", n, "\nm=1\n", most, count - made);
                made += (unsigned long)fixed(0, "k=", n, "", most, count - made);
                made += (unsigned long)fixed(0, "[", n, "]\nm=1\n", most, count - made);
            }
            for (n = 197; n <= 232; n++) {
                text t;
                if (count == made)
                    break;
                t.length = 0, t.most = most;
                put(&t, (int)below(4));
                puts_in(&t, "k=");
                for (k = 0; k < n; k++)
                    put(&t, 'v');
                put(&t, 0);
                puts_in(&t, "\nm=1\nn=2\n[s]\no=3\n");
                emit(t.bytes, t.length), made++;
            }
            for (n = 45; n <= 53; n++) {
                made += (unsigned long)fixed(0, "[", n, "]\nk=v\n", most, count - made);
                made += (unsigned long)fixed(0, "", n, "=v\n more\n", most, count - made);
                made += (unsigned long)fixed(0, "", n, "\n", most, count - made);
            }
            for (k = 1; k < 4; k++)
                made += (unsigned long)fixed((int)k, "a=1\nb=2\n c\n[s]\nd=3\ne=4\nf=5\n", 0, "", most, count - made);
        } else
            for (n = most - 3; n <= most; n++) {
                made += (unsigned long)fixed(select, " ", n - (size_t)(select >= 0) - 2, " ", most, count - made);
                made += (unsigned long)fixed(select, "", n, "", most, count - made);
            }
    }

    /* The drawn cases. */
    for (; made < count; made++) {
        text t;
        t.length = 0, t.most = leaves[which].most;
        leaves[which].drawn(&t);
        emit(t.bytes, t.length);
    }
    return fclose(out) == 0 ? 0 : 3;
}
