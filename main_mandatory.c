#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <signal.h>
#include <errno.h>
#include <fcntl.h>

#ifdef USE_LIBASM_HEADER
# include "libasm.h"
#else
size_t  ft_strlen(const char *s);
char    *ft_strcpy(char *dst, const char *src);
int     ft_strcmp(const char *s1, const char *s2);
ssize_t ft_write(int fd, const void *buf, size_t count);
ssize_t ft_read(int fd, void *buf, size_t count);
char    *ft_strdup(const char *s);
#endif

#define LENGTH(a) (sizeof(a) / sizeof((a)[0]))

/* Return 0 on failure; return 1 at the end of a successful test. */
#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "    assertion failed (line %d): %s\n", \
            __LINE__, #condition); \
        return (0); \
    } \
} while (0)

typedef int (*t_test_fn)(void);

static unsigned int g_passed;
static unsigned int g_failed;
static int          g_direct;

/* Isolate faults so a bad assembly function does not stop the whole suite. */
static void run_test(const char *name, t_test_fn fn)
{
    pid_t pid;
    pid_t result;
    int status;
    int ok;

    printf("  %-48s ", name);
    fflush(NULL);
    if (g_direct)
        ok = fn();
    else
    {
        pid = fork();
        if (pid == -1)
        {
            perror("fork");
            exit(EXIT_FAILURE);
        }
        if (pid == 0)
        {
            alarm(3);
            ok = fn();
            fflush(NULL);
            _exit(ok ? EXIT_SUCCESS : EXIT_FAILURE);
        }
        do {
            result = waitpid(pid, &status, 0);
        } while (result == -1 && errno == EINTR);
        if (result == -1)
        {
            perror("waitpid");
            exit(EXIT_FAILURE);
        }
        ok = WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS;
        if (WIFSIGNALED(status))
        {
            printf("[signal %d: %s] ", WTERMSIG(status),
                WTERMSIG(status) == SIGALRM ? "timeout" : "crash");
        }
    }
    if (ok)
    {
        printf("[OK]\n");
        ++g_passed;
    }
    else
    {
        printf("[KO]\n");
        ++g_failed;
    }
}

/* ================================================================ */
/*                        Common string cases                       */
/* ================================================================ */

typedef struct s_string_case
{
    const char *name;
    const char *value;
} t_string_case;

static const t_string_case g_strings[] = {
    {"empty string", ""},
    {"one character", "A"},
    {"normal string", "42 libasm"},
    {"spaces only", "    "},
    {"leading and trailing spaces", "  hello  "},
    {"tabs and newlines", "\t\nhello\r\v\f"},
    {"digits", "0123456789"},
    {"punctuation", "!@#$%^&*()_+-="},
    {"UTF-8 bytes", "\xc3\xa9\xc3\xa0\xe2\x82\xac"},
    {"unsigned bytes above 127", "\x80\xff\xfe"},
    {"embedded NUL terminates string", "abc\0def"}
};

static size_t g_string_index;

/* Copy the string into mutable storage with nonzero bytes after its NUL. */
static void make_string(char *dst, size_t cap, const char *value)
{
    size_t len = strlen(value);

    if (len >= cap)
    {
        fprintf(stderr, "internal tester error: string too long\n");
        exit(EXIT_FAILURE);
    }
    memset(dst, 0x5a, cap);
    memcpy(dst, value, len);
    dst[len] = '\0';
}

static void fill_long_string(char *s, size_t len)
{
    size_t i;

    for (i = 0; i < len; ++i)
        s[i] = (char)('a' + i % 26);
    s[len] = '\0';
}

/* ================================================================ */
/*                          ft_strlen                               */
/* ================================================================ */

static int check_strlen(char *s)
{
    size_t expected = strlen(s);
    size_t actual = ft_strlen(s);

    if (actual != expected)
    {
        fprintf(stderr, "    expected %zu, got %zu\n", expected, actual);
        return (0);
    }
    return (1);
}

static int test_strlen(void)
{
    char s[256];
    char before[256];

    make_string(s, sizeof(s), g_strings[g_string_index].value);
    memcpy(before, s, sizeof(s));
    CHECK(check_strlen(s));
    CHECK(memcmp(s, before, sizeof(s)) == 0);
    return (1);
}

static int test_strlen_long(void)
{
    char s[8193];

    fill_long_string(s, sizeof(s) - 1);
    return (check_strlen(s));
}

static int test_strlen_unaligned(void)
{
    char s[128];
    size_t i;

    for (i = 0; i < 16; ++i)
    {
        make_string(s + i, sizeof(s) - i, "unaligned string");
        CHECK(check_strlen(s + i));
    }
    return (1);
}

static int test_strlen_boundary(void)
{
    long page_size = sysconf(_SC_PAGESIZE);
    char *mapping;
    char *s;
    int ok;

    CHECK(page_size > 16);
    mapping = mmap(NULL, (size_t)page_size * 2, PROT_READ | PROT_WRITE,
            MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    CHECK(mapping != MAP_FAILED);
    CHECK(mprotect(mapping + page_size, (size_t)page_size, PROT_NONE) == 0);
    s = mapping + page_size - 8;
    memcpy(s, "abcdefg", 8);
    ok = check_strlen(s);
    munmap(mapping, (size_t)page_size * 2);
    return (ok);
}

/* ================================================================ */
/*                          ft_strcpy                               */
/* ================================================================ */

static int check_strcpy(const char *source)
{
    char src[8193];
    char original[8193];
    unsigned char actual[8225];
    unsigned char expected[8225];
    char *dest = (char *)actual + 8;
    char *result;

    make_string(src, sizeof(src), source);
    memcpy(original, src, sizeof(src));
    memset(actual, 0xa5, sizeof(actual));
    memset(expected, 0xa5, sizeof(expected));
    strcpy((char *)expected + 8, src);

    result = ft_strcpy(dest, src);
    CHECK(result == dest);
    CHECK(memcmp(actual, expected, sizeof(actual)) == 0);
    CHECK(memcmp(src, original, sizeof(src)) == 0);
    return (1);
}

static int test_strcpy(void)
{
    return (check_strcpy(g_strings[g_string_index].value));
}

static int test_strcpy_long(void)
{
    char s[8193];

    fill_long_string(s, sizeof(s) - 1);
    return (check_strcpy(s));
}

static int test_strcpy_reuse(void)
{
    char dst[32];
    char expected[32];

    memset(dst, 'X', sizeof(dst));
    memset(expected, 'X', sizeof(expected));
    CHECK(ft_strcpy(dst, "abcdefghijkl") == dst);
    strcpy(expected, "abcdefghijkl");
    CHECK(ft_strcpy(dst, "42") == dst);
    strcpy(expected, "42");
    CHECK(memcmp(dst, expected, sizeof(dst)) == 0);
    CHECK(ft_strcpy(dst, "") == dst);
    strcpy(expected, "");
    CHECK(memcmp(dst, expected, sizeof(dst)) == 0);
    return (1);
}

static int test_strcpy_exact_capacity(void)
{
    char *dst = malloc(4);
    int ok;

    CHECK(dst != NULL);
    ok = ft_strcpy(dst, "abc") == dst && memcmp(dst, "abc", 4) == 0;
    free(dst);
    CHECK(ok);
    return (1);
}

/* ================================================================ */
/*                          ft_strcmp                               */
/* ================================================================ */

typedef struct s_cmp_case
{
    const char *name;
    const char *a;
    const char *b;
} t_cmp_case;

static const t_cmp_case g_cmp_cases[] = {
    {"both empty", "", ""},
    {"identical characters", "a", "a"},
    {"identical strings", "42 libasm", "42 libasm"},
    {"first character smaller", "abc", "bbc"},
    {"first character greater", "bbc", "abc"},
    {"difference in middle", "abcde", "abXde"},
    {"difference at end", "abcd", "abce"},
    {"first string is shorter", "hello", "helloo"},
    {"second string is shorter", "helloo", "hello"},
    {"first string empty", "", "abc"},
    {"second string empty", "abc", ""},
    {"case-sensitive comparison", "Apple", "apple"},
    {"whitespace vs letter", " abc", "abc"},
    {"unsigned: 255 > 1", "\xff", "\x01"},
    {"unsigned: 128 > 127", "\x80", "\x7f"},
    {"unsigned: 127 < 128", "\x7f", "\x80"},
    {"unsigned: 254 < 255", "\xfe", "\xff"},
    {"unsigned: empty < 255", "", "\xff"},
    {"unsigned: 255 > empty", "\xff", ""},
    {"embedded NUL stops comparison", "abc\0X", "abc\0Y"},
    {"UTF-8 bytes", "\xc3\xa9", "\xc3\xa0"}
};

static size_t g_cmp_index;

static int sign_of(int n)
{
    return ((n > 0) - (n < 0));
}

static int check_strcmp(const char *a, const char *b)
{
    int expected = strcmp(a, b);
    int result = ft_strcmp(a, b);

    /* strcmp guarantees only the sign, not an exact nonzero magnitude. */
    if (sign_of(result) != sign_of(expected))
    {
        fprintf(stderr, "    expected sign %d (libc=%d), got %d\n",
            sign_of(expected), expected, result);
        return (0);
    }
    return (1);
}

static int test_strcmp(void)
{
    char a[256];
    char b[256];
    char original_a[256];
    char original_b[256];
    const t_cmp_case *c = &g_cmp_cases[g_cmp_index];

    make_string(a, sizeof(a), c->a);
    make_string(b, sizeof(b), c->b);
    /* Confirm that bytes after the NUL really differ in this case. */
    if (strcmp(c->name, "embedded NUL stops comparison") == 0)
    {
        a[4] = 'X';
        b[4] = 'Y';
    }
    memcpy(original_a, a, sizeof(a));
    memcpy(original_b, b, sizeof(b));
    CHECK(check_strcmp(a, b));
    CHECK(memcmp(original_a, a, sizeof(a)) == 0);
    CHECK(memcmp(original_b, b, sizeof(b)) == 0);
    return (1);
}

static int test_strcmp_long_equal(void)
{
    char a[8193];
    char b[8193];

    fill_long_string(a, sizeof(a) - 1);
    memcpy(b, a, sizeof(a));
    return (check_strcmp(a, b));
}

static int test_strcmp_long_difference(void)
{
    char a[8193];
    char b[8193];

    fill_long_string(a, sizeof(a) - 1);
    memcpy(b, a, sizeof(a));
    b[8191] = 'z';
    CHECK(check_strcmp(a, b));
    CHECK(check_strcmp(b, a));
    return (1);
}

static int test_strcmp_same_address(void)
{
    char s[] = "same pointer";

    CHECK(ft_strcmp(s, s) == 0);
    return (1);
}

/* ================================================================ */
/*                          I/O helpers                             */
/* ================================================================ */

/* Binary fixture includes all byte values, including 0 and 255. */
static void fill_bytes(unsigned char *buf, size_t len)
{
    size_t i;

    for (i = 0; i < len; ++i)
        buf[i] = (unsigned char)((i * 37u) & 255u);
}

/* Use libc for fixtures: a broken ft_write won't spoil ft_read tests. */
static int write_all(int fd, const void *data, size_t count)
{
    const unsigned char *p = data;

    while (count != 0)
    {
        ssize_t n = write(fd, p, count);

        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0)
            return (0);
        p += n;
        count -= (size_t)n;
    }
    return (1);
}

static int read_all(int fd, void *data, size_t count)
{
    unsigned char *p = data;

    while (count != 0)
    {
        ssize_t n = read(fd, p, count);

        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0)
            return (0);
        p += n;
        count -= (size_t)n;
    }
    return (1);
}

static int check_io_result(ssize_t result, int saved_errno,
    ssize_t expected_result, int expected_errno)
{
    if (result != expected_result || saved_errno != expected_errno)
    {
        fprintf(stderr,
            "    expected return=%zd errno=%d (%s), got return=%zd errno=%d (%s)\n",
            expected_result, expected_errno, strerror(expected_errno),
            result, saved_errno, strerror(saved_errno));
        return (0);
    }
    return (1);
}

static int make_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL);

    return (flags >= 0 && fcntl(fd, F_SETFL, flags | O_NONBLOCK) == 0);
}

/* ================================================================ */
/*                           ft_write                               */
/* ================================================================ */

static int check_write_bytes(const unsigned char *data, size_t count)
{
    FILE *file;
    int fd;
    unsigned char buffer[8193];
    ssize_t result;
    int saved_errno;
    int content_ok;
    off_t pos;

    CHECK(count < sizeof(buffer));
    file = tmpfile();
    CHECK(file != NULL);
    fd = fileno(file);
    errno = EDOM;
    result = ft_write(fd, data, count);
    saved_errno = errno;
    pos = lseek(fd, 0, SEEK_CUR);
    content_ok = lseek(fd, 0, SEEK_SET) == 0
        && read_all(fd, buffer, count)
        && memcmp(data, buffer, count) == 0
        && read(fd, buffer, 1) == 0;
    fclose(file);
    CHECK(check_io_result(result, saved_errno, (ssize_t)count, EDOM));
    CHECK(pos == (off_t)count);
    CHECK(content_ok);
    return (1);
}

static int test_write_text(void)
{
    const unsigned char data[] = "hello libasm\n";

    return (check_write_bytes(data, sizeof(data) - 1));
}

static int test_write_zero(void)
{
    const unsigned char data[] = "unchanged";

    return (check_write_bytes(data, 0));
}

static int test_write_one(void)
{
    const unsigned char data[] = {0xff};

    return (check_write_bytes(data, 1));
}

static int test_write_binary(void)
{
    const unsigned char data[] = {'A', 0, 'B', 0xff, 0, 'C'};

    return (check_write_bytes(data, sizeof(data)));
}

static int test_write_large(void)
{
    unsigned char data[8192];

    fill_bytes(data, sizeof(data));
    return (check_write_bytes(data, sizeof(data)));
}

static int test_write_pipe(void)
{
    int p[2];
    char msg[] = "pipe message";
    char received[sizeof(msg)] = {0};
    ssize_t result;
    int saved_errno;
    int ok;

    CHECK(pipe(p) == 0);
    errno = EDOM;
    result = ft_write(p[1], msg, sizeof(msg));
    saved_errno = errno;
    close(p[1]);
    ok = read_all(p[0], received, sizeof(received))
        && memcmp(msg, received, sizeof(msg)) == 0;
    close(p[0]);
    CHECK(check_io_result(result, saved_errno, (ssize_t)sizeof(msg), EDOM));
    CHECK(ok);
    return (1);
}

static int test_write_invalid_fd(void)
{
    char c = 'A';
    ssize_t result;
    int saved_errno;

    errno = 0;
    result = ft_write(-1, &c, 1);
    saved_errno = errno;
    return (check_io_result(result, saved_errno, -1, EBADF));
}

static int test_write_closed_fd(void)
{
    int p[2];
    char c = 'A';
    ssize_t result;
    int saved_errno;

    CHECK(pipe(p) == 0);
    close(p[1]);
    errno = 0;
    result = ft_write(p[1], &c, 1);
    saved_errno = errno;
    close(p[0]);
    return (check_io_result(result, saved_errno, -1, EBADF));
}

static int test_write_wrong_end(void)
{
    int p[2];
    char c = 'A';
    ssize_t result;
    int saved_errno;

    CHECK(pipe(p) == 0);
    errno = 0;
    result = ft_write(p[0], &c, 1);
    saved_errno = errno;
    close(p[0]);
    close(p[1]);
    return (check_io_result(result, saved_errno, -1, EBADF));
}

static int test_write_broken_pipe(void)
{
    int p[2];
    char c = 'A';
    struct sigaction action;
    struct sigaction previous;
    ssize_t result;
    int saved_errno;

    memset(&action, 0, sizeof(action));
    action.sa_handler = SIG_IGN;
    sigemptyset(&action.sa_mask);
    CHECK(pipe(p) == 0);
    CHECK(sigaction(SIGPIPE, &action, &previous) == 0);
    close(p[0]);
    errno = 0;
    result = ft_write(p[1], &c, 1);
    saved_errno = errno;
    close(p[1]);
    sigaction(SIGPIPE, &previous, NULL);
    return (check_io_result(result, saved_errno, -1, EPIPE));
}

static int test_write_nonblocking_full(void)
{
    int p[2];
    char data[1024] = {0};
    ssize_t n;
    ssize_t result;
    int saved_errno;

    CHECK(pipe(p) == 0);
    CHECK(make_nonblocking(p[1]));
    do {
        n = write(p[1], data, sizeof(data));
    } while (n > 0 || (n < 0 && errno == EINTR));
    CHECK(n == -1 && errno == EAGAIN);
    errno = 0;
    result = ft_write(p[1], data, 1);
    saved_errno = errno;
    close(p[0]);
    close(p[1]);
    return (check_io_result(result, saved_errno, -1, EAGAIN));
}

static int test_write_partial(void)
{
    int p[2];
    int capacity;
    size_t requested;
    unsigned char *data;
    unsigned char *received;
    ssize_t result;
    int saved_errno;
    int ok;

    CHECK(pipe(p) == 0);
    CHECK(make_nonblocking(p[1]));
    capacity = fcntl(p[1], F_GETPIPE_SZ);
    CHECK(capacity > 0);
    requested = (size_t)capacity + 4096;
    data = malloc(requested);
    received = malloc((size_t)capacity);
    CHECK(data != NULL && received != NULL);
    fill_bytes(data, requested);
    errno = EDOM;
    result = ft_write(p[1], data, requested);
    saved_errno = errno;
    close(p[1]);
    ok = result == capacity
        && read_all(p[0], received, (size_t)capacity)
        && memcmp(data, received, (size_t)capacity) == 0
        && read(p[0], received, 1) == 0;
    close(p[0]);
    free(received);
    free(data);
    CHECK(check_io_result(result, saved_errno, capacity, EDOM));
    CHECK(ok);
    return (1);
}

static int test_write_bad_address(void)
{
    int p[2];
    void *blocked = mmap(NULL, 4096, PROT_NONE,
        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    ssize_t result;
    int saved_errno;

    CHECK(blocked != MAP_FAILED);
    CHECK(pipe(p) == 0);
    errno = 0;
    result = ft_write(p[1], blocked, 1);
    saved_errno = errno;
    close(p[0]);
    close(p[1]);
    munmap(blocked, 4096);
    return (check_io_result(result, saved_errno, -1, EFAULT));
}

/* ================================================================ */
/*                            ft_read                               */
/* ================================================================ */

static int check_read_bytes(const unsigned char *data, size_t len,
    size_t requested)
{
    FILE *file;
    int fd;
    unsigned char actual[8224];
    unsigned char expected[8224];
    size_t expected_count = len < requested ? len : requested;
    ssize_t result;
    int saved_errno;
    off_t pos;

    CHECK(requested <= sizeof(actual) - 16);
    memset(actual, 0xa5, sizeof(actual));
    memset(expected, 0xa5, sizeof(expected));
    memcpy(expected + 8, data, expected_count);
    file = tmpfile();
    CHECK(file != NULL);
    fd = fileno(file);
    CHECK(write_all(fd, data, len));
    CHECK(lseek(fd, 0, SEEK_SET) == 0);
    errno = EDOM;
    result = ft_read(fd, actual + 8, requested);
    saved_errno = errno;
    pos = lseek(fd, 0, SEEK_CUR);
    fclose(file);
    CHECK(check_io_result(result, saved_errno, (ssize_t)expected_count, EDOM));
    CHECK(pos == (off_t)expected_count);
    CHECK(memcmp(expected, actual, sizeof(actual)) == 0);
    return (1);
}

static int test_read_text(void)
{
    const unsigned char data[] = "hello libasm\n";

    return (check_read_bytes(data, sizeof(data) - 1, sizeof(data) - 1));
}

static int test_read_zero(void)
{
    const unsigned char data[] = "unchanged";

    return (check_read_bytes(data, sizeof(data) - 1, 0));
}

static int test_read_one(void)
{
    const unsigned char data[] = {0xff, 0x00, 0xa5};

    return (check_read_bytes(data, sizeof(data), 1));
}

static int test_read_binary(void)
{
    const unsigned char data[] = {'A', 0, 'B', 0xff, 0, 'C'};

    return (check_read_bytes(data, sizeof(data), sizeof(data)));
}

static int test_read_partial(void)
{
    const unsigned char data[] = "42";

    return (check_read_bytes(data, sizeof(data) - 1, 64));
}

static int test_read_eof(void)
{
    const unsigned char data[] = "";

    return (check_read_bytes(data, 0, 64));
}

static int test_read_large(void)
{
    unsigned char data[8192];

    fill_bytes(data, sizeof(data));
    return (check_read_bytes(data, sizeof(data), sizeof(data)));
}

static int test_read_pipe_eof(void)
{
    int p[2];
    char buf[16] = {0};
    ssize_t first;
    ssize_t second;
    int err_first;
    int err_second;

    CHECK(pipe(p) == 0);
    CHECK(write_all(p[1], "pipe", 4));
    close(p[1]);
    errno = EDOM;
    first = ft_read(p[0], buf, sizeof(buf));
    err_first = errno;
    errno = EDOM;
    second = ft_read(p[0], buf + 4, sizeof(buf) - 4);
    err_second = errno;
    close(p[0]);
    CHECK(check_io_result(first, err_first, 4, EDOM));
    CHECK(check_io_result(second, err_second, 0, EDOM));
    CHECK(memcmp(buf, "pipe\0", 5) == 0);
    return (1);
}

static int test_read_successive(void)
{
    FILE *file = tmpfile();
    int fd;
    char data[8] = {0};
    ssize_t a;
    ssize_t b;
    ssize_t c;
    int ea;
    int eb;
    int ec;

    CHECK(file != NULL);
    fd = fileno(file);
    CHECK(write_all(fd, "abcdefg", 7));
    CHECK(lseek(fd, 0, SEEK_SET) == 0);
    errno = EDOM;
    a = ft_read(fd, data, 2);
    ea = errno;
    errno = EDOM;
    b = ft_read(fd, data + 2, 5);
    eb = errno;
    errno = EDOM;
    c = ft_read(fd, data + 7, 1);
    ec = errno;
    fclose(file);
    CHECK(check_io_result(a, ea, 2, EDOM));
    CHECK(check_io_result(b, eb, 5, EDOM));
    CHECK(check_io_result(c, ec, 0, EDOM));
    CHECK(memcmp(data, "abcdefg", 8) == 0);
    return (1);
}

static int test_read_invalid_fd(void)
{
    char c = 'X';
    ssize_t result;
    int saved_errno;

    errno = 0;
    result = ft_read(-1, &c, 1);
    saved_errno = errno;
    CHECK(c == 'X');
    return (check_io_result(result, saved_errno, -1, EBADF));
}

static int test_read_closed_fd(void)
{
    int p[2];
    char c = 'X';
    ssize_t result;
    int saved_errno;

    CHECK(pipe(p) == 0);
    close(p[0]);
    errno = 0;
    result = ft_read(p[0], &c, 1);
    saved_errno = errno;
    close(p[1]);
    CHECK(c == 'X');
    return (check_io_result(result, saved_errno, -1, EBADF));
}

static int test_read_wrong_end(void)
{
    int p[2];
    char c = 'X';
    ssize_t result;
    int saved_errno;

    CHECK(pipe(p) == 0);
    errno = 0;
    result = ft_read(p[1], &c, 1);
    saved_errno = errno;
    close(p[0]);
    close(p[1]);
    CHECK(c == 'X');
    return (check_io_result(result, saved_errno, -1, EBADF));
}

static int test_read_directory(void)
{
    int fd = open(".", O_RDONLY | O_DIRECTORY);
    char c = 'X';
    ssize_t result;
    int saved_errno;

    CHECK(fd >= 0);
    errno = 0;
    result = ft_read(fd, &c, 1);
    saved_errno = errno;
    close(fd);
    CHECK(c == 'X');
    return (check_io_result(result, saved_errno, -1, EISDIR));
}

static int test_read_nonblocking_empty(void)
{
    int p[2];
    char c = 'X';
    ssize_t result;
    int saved_errno;

    CHECK(pipe(p) == 0);
    CHECK(make_nonblocking(p[0]));
    errno = 0;
    result = ft_read(p[0], &c, 1);
    saved_errno = errno;
    close(p[0]);
    close(p[1]);
    CHECK(c == 'X');
    return (check_io_result(result, saved_errno, -1, EAGAIN));
}

static int test_read_bad_address(void)
{
    int p[2];
    void *blocked = mmap(NULL, 4096, PROT_NONE,
        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    ssize_t result;
    int saved_errno;

    CHECK(blocked != MAP_FAILED);
    CHECK(pipe(p) == 0);
    CHECK(write_all(p[1], "X", 1));
    errno = 0;
    result = ft_read(p[0], blocked, 1);
    saved_errno = errno;
    close(p[0]);
    close(p[1]);
    munmap(blocked, 4096);
    return (check_io_result(result, saved_errno, -1, EFAULT));
}

/* ================================================================ */
/*                          ft_strdup                               */
/* ================================================================ */

static int check_strdup(const char *source)
{
    char src[8193];
    char original[8193];
    char *result;
    int ok;

    make_string(src, sizeof(src), source);
    memcpy(original, src, sizeof(original));
    result = ft_strdup(src);
    CHECK(result != NULL);
    CHECK(result != src);
    /* Exact bytes including the final NUL. */
    ok = memcmp(result, original, strlen(original) + 1) == 0;
    if (ok && result[0] != '\0')
        result[0] = (char)(result[0] ^ 1);
    free(result);
    CHECK(ok);
    CHECK(memcmp(src, original, sizeof(src)) == 0);
    return (1);
}

static int test_strdup(void)
{
    return (check_strdup(g_strings[g_string_index].value));
}

static int test_strdup_long(void)
{
    char s[8193];

    fill_long_string(s, sizeof(s) - 1);
    return (check_strdup(s));
}

static int test_strdup_independent(void)
{
    char source[] = "hello";
    char *first = ft_strdup(source);
    char *second = ft_strdup(source);

    CHECK(first != NULL && second != NULL);
    CHECK(first != second && first != source && second != source);
    CHECK(strcmp(first, source) == 0 && strcmp(second, source) == 0);
    first[0] = 'H';
    source[1] = 'A';
    CHECK(strcmp(first, "Hello") == 0);
    CHECK(strcmp(second, "hello") == 0);
    free(first);
    free(second);
    return (1);
}

static int test_strdup_many(void)
{
    char *copies[128];
    char source[] = "repeat";
    size_t i;
    size_t j;

    for (i = 0; i < LENGTH(copies); ++i)
    {
        copies[i] = ft_strdup(source);
        CHECK(copies[i] != NULL && copies[i] != source);
        CHECK(strcmp(copies[i], source) == 0);
        for (j = 0; j < i; ++j)
            CHECK(copies[i] != copies[j]);
    }
    for (i = 0; i < LENGTH(copies); ++i)
        free(copies[i]);
    return (1);
}

/* ================================================================ */
/*                              Main                                */
/* ================================================================ */

static int selected(const char *group, const char *name)
{
    return (!strcmp(group, "all") || !strcmp(group, name));
}

int main(int argc, char **argv)
{
    const char *group = "all";
    int i;

    for (i = 1; i < argc; ++i)
    {
        if (!strcmp(argv[i], "--direct"))
            g_direct = 1;
        else if (!strcmp(argv[i], "all") || !strcmp(argv[i], "strlen")
            || !strcmp(argv[i], "strcpy") || !strcmp(argv[i], "strcmp")
            || !strcmp(argv[i], "write") || !strcmp(argv[i], "read")
            || !strcmp(argv[i], "strdup"))
            group = argv[i];
        else
        {
            fprintf(stderr, "Usage: %s [all|strlen|strcpy|strcmp|write|read|strdup]"
                " [--direct]\n", argv[0]);
            return (EXIT_FAILURE);
        }
    }
    if (selected(group, "strlen"))
    {
        printf("\n=== ft_strlen ===\n");
        for (g_string_index = 0; g_string_index < LENGTH(g_strings); ++g_string_index)
            run_test(g_strings[g_string_index].name, test_strlen);
        run_test("8192-byte string", test_strlen_long);
        run_test("16 different pointer alignments", test_strlen_unaligned);
        run_test("NUL at end of accessible memory page", test_strlen_boundary);
    }
    if (selected(group, "strcpy"))
    {
        printf("\n=== ft_strcpy ===\n");
        for (g_string_index = 0; g_string_index < LENGTH(g_strings); ++g_string_index)
            run_test(g_strings[g_string_index].name, test_strcpy);
        run_test("8192-byte string", test_strcpy_long);
        run_test("reuse buffer with shorter strings", test_strcpy_reuse);
        run_test("destination capacity exactly strlen + 1", test_strcpy_exact_capacity);
    }
    if (selected(group, "strcmp"))
    {
        printf("\n=== ft_strcmp ===\n");
        for (g_cmp_index = 0; g_cmp_index < LENGTH(g_cmp_cases); ++g_cmp_index)
            run_test(g_cmp_cases[g_cmp_index].name, test_strcmp);
        run_test("8192-byte identical strings", test_strcmp_long_equal);
        run_test("8192-byte strings differ at last byte", test_strcmp_long_difference);
        run_test("same pointer", test_strcmp_same_address);
    }
    if (selected(group, "write"))
    {
        printf("\n=== ft_write ===\n");
        run_test("text to regular file", test_write_text);
        run_test("zero-byte write", test_write_zero);
        run_test("one byte (0xff)", test_write_one);
        run_test("binary data including NUL", test_write_binary);
        run_test("8192 bytes to regular file", test_write_large);
        run_test("write to pipe", test_write_pipe);
        run_test("invalid fd (EBADF)", test_write_invalid_fd);
        run_test("closed fd (EBADF)", test_write_closed_fd);
        run_test("read-only pipe end (EBADF)", test_write_wrong_end);
        run_test("broken pipe (EPIPE)", test_write_broken_pipe);
        run_test("full nonblocking pipe (EAGAIN)", test_write_nonblocking_full);
        run_test("partial write to nonblocking pipe", test_write_partial);
        run_test("inaccessible source buffer (EFAULT)", test_write_bad_address);
    }
    if (selected(group, "read"))
    {
        printf("\n=== ft_read ===\n");
        run_test("text from regular file", test_read_text);
        run_test("zero-byte read", test_read_zero);
        run_test("read one byte (0xff)", test_read_one);
        run_test("binary data including NUL", test_read_binary);
        run_test("short read (fewer bytes than requested)", test_read_partial);
        run_test("empty file (EOF)", test_read_eof);
        run_test("8192 bytes from regular file", test_read_large);
        run_test("pipe, partial read then EOF", test_read_pipe_eof);
        run_test("successive reads and file offset", test_read_successive);
        run_test("invalid fd (EBADF)", test_read_invalid_fd);
        run_test("closed fd (EBADF)", test_read_closed_fd);
        run_test("write-only pipe end (EBADF)", test_read_wrong_end);
        run_test("read directory (EISDIR)", test_read_directory);
        run_test("empty nonblocking pipe (EAGAIN)", test_read_nonblocking_empty);
        run_test("inaccessible destination buffer (EFAULT)", test_read_bad_address);
    }
    if (selected(group, "strdup"))
    {
        printf("\n=== ft_strdup ===\n");
        for (g_string_index = 0; g_string_index < LENGTH(g_strings); ++g_string_index)
            run_test(g_strings[g_string_index].name, test_strdup);
        run_test("8192-byte string", test_strdup_long);
        run_test("independent writable allocations", test_strdup_independent);
        run_test("128 simultaneous allocations", test_strdup_many);
    }
    printf("\n=== Results ===\n");
    printf("Passed: %u/%u | Failed: %u\n",
        g_passed, g_passed + g_failed, g_failed);
    return (g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE);
}
