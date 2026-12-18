#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>

/* libasm mandatory functions */
size_t  ft_strlen(const char *s);
char    *ft_strcpy(char *dst, const char *src);
int     ft_strcmp(const char *s1, const char *s2);
ssize_t ft_write(int fd, const void *buf, size_t count);
ssize_t ft_read(int fd, void *buf, size_t count);
char    *ft_strdup(const char *s);

static unsigned int g_tests = 0;

#define CHECK(expr) do { \
    ++g_tests; \
    if (!(expr)) { \
        fprintf(stderr, "[FAIL] line %d: %s\n", __LINE__, #expr); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static int sign_of(int n)
{
    return ((n > 0) - (n < 0));
}

static void test_strlen(void)
{
    char large[8193];
    char embedded[] = {'4', '2', '\0', 'x', '\0'};
    const char *samples[] = {"", "a", "42 libasm", "Hello world!\n", embedded};
    size_t i;

    memset(large, 'A', sizeof(large) - 1);
    large[sizeof(large) - 1] = '\0';
    for (i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i)
        CHECK(ft_strlen(samples[i]) == strlen(samples[i]));
    CHECK(ft_strlen(large) == strlen(large));
    puts("[OK] ft_strlen");
}

static void test_strcpy(void)
{
    char src[8193];
    char dst[8195];
    char ref[8195];
    const char *samples[] = {"", "a", "Hello, 42!", "abc\0def", src};
    size_t i;

    memset(src, 'B', sizeof(src) - 1);
    src[sizeof(src) - 1] = '\0';
    for (i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i)
    {
        memset(dst, '#', sizeof(dst));
        memset(ref, '#', sizeof(ref));
        CHECK(ft_strcpy(dst + 1, samples[i]) == dst + 1);
        strcpy(ref + 1, samples[i]);
        /* Check the whole buffer, including bytes outside the string. */
        CHECK(memcmp(dst, ref, sizeof(dst)) == 0);
    }
    puts("[OK] ft_strcpy");
}

static void test_strcmp(void)
{
    const char *pairs[][2] = {
        {"", ""}, {"", "a"}, {"a", ""}, {"abc", "abc"},
        {"abc", "abd"}, {"abd", "abc"}, {"abc", "abcd"},
        {"abcd", "abc"}, {"Hello", "hello"},
        {"\xFF", "\x01"}, {"\x01", "\xFF"}, {"\x80", "\x7F"},
        {"a\0b", "a\0c"}
    };
    char a[8193];
    char b[8193];
    size_t i;

    for (i = 0; i < sizeof(pairs) / sizeof(pairs[0]); ++i)
        CHECK(sign_of(ft_strcmp(pairs[i][0], pairs[i][1]))
            == sign_of(strcmp(pairs[i][0], pairs[i][1])));
    memset(a, 'A', sizeof(a) - 1);
    a[sizeof(a) - 1] = '\0';
    memcpy(b, a, sizeof(a));
    CHECK(ft_strcmp(a, b) == 0);
    b[sizeof(b) - 2] = 'B';
    CHECK(sign_of(ft_strcmp(a, b)) == sign_of(strcmp(a, b)));
    puts("[OK] ft_strcmp");
}

static void test_write(void)
{
    int fd[2];
    const char data[] = {'4', '2', '\0', 'X', '\n'};
    char buf[32];
    ssize_t expected;
    ssize_t actual;
    int expected_errno;

    CHECK(pipe(fd) == 0);
    CHECK(ft_write(fd[1], data, 0) == 0);
    CHECK(ft_write(fd[1], data, sizeof(data)) == (ssize_t)sizeof(data));
    CHECK(close(fd[1]) == 0);

    /* Use libc read to check the actual bytes written. */
    CHECK(read(fd[0], buf, sizeof(buf)) == (ssize_t)sizeof(data));
    CHECK(memcmp(data, buf, sizeof(data)) == 0);
    CHECK(read(fd[0], buf, sizeof(buf)) == 0);
    CHECK(close(fd[0]) == 0);

    /* Compare the error and errno with libc for an invalid fd. */
    errno = 0;
    expected = write(-1, data, sizeof(data));
    expected_errno = errno;
    errno = 0;
    actual = ft_write(-1, data, sizeof(data));
    CHECK(actual == expected && actual == -1);
    CHECK(errno == expected_errno && errno == EBADF);
    puts("[OK] ft_write");
}

static void test_read(void)
{
    int fd[2];
    const char data[] = {'4', '2', '\0', 'X', '\n'};
    char buf[32];
    char ref[32];
    ssize_t expected;
    ssize_t actual;
    int expected_errno;

    CHECK(pipe(fd) == 0);
    /* Use libc write so we test ft_read independently. */
    CHECK(write(fd[1], data, sizeof(data)) == (ssize_t)sizeof(data));
    CHECK(close(fd[1]) == 0);

    memset(buf, '#', sizeof(buf));
    memset(ref, '#', sizeof(ref));
    CHECK(ft_read(fd[0], buf, 0) == 0);
    CHECK(memcmp(buf, ref, sizeof(buf)) == 0);
    CHECK(ft_read(fd[0], buf, 2) == 2);
    memcpy(ref, data, 2);
    CHECK(memcmp(buf, ref, sizeof(buf)) == 0);
    CHECK(ft_read(fd[0], buf + 2, sizeof(buf) - 2)
        == (ssize_t)(sizeof(data) - 2));
    memcpy(ref + 2, data + 2, sizeof(data) - 2);
    CHECK(memcmp(buf, ref, sizeof(buf)) == 0);

    /* EOF must return 0 without modifying the buffer. */
    CHECK(ft_read(fd[0], buf, sizeof(buf)) == 0);
    CHECK(memcmp(buf, ref, sizeof(buf)) == 0);
    CHECK(close(fd[0]) == 0);

    errno = 0;
    expected = read(-1, buf, sizeof(buf));
    expected_errno = errno;
    errno = 0;
    actual = ft_read(-1, buf, sizeof(buf));
    CHECK(actual == expected && actual == -1);
    CHECK(errno == expected_errno && errno == EBADF);
    puts("[OK] ft_read");
}

static void check_strdup(const char *src)
{
    char *copy = ft_strdup(src);
    char *ref = strdup(src);

    CHECK(copy != NULL);
    CHECK(ref != NULL);
    CHECK(copy != src);
    CHECK(strcmp(copy, ref) == 0);
    free(copy);
    free(ref);
}

static void test_strdup(void)
{
    char large[8193];
    char src[] = "Hello";
    char *copy;

    memset(large, 'C', sizeof(large) - 1);
    large[sizeof(large) - 1] = '\0';
    check_strdup("");
    check_strdup("42 libasm");
    check_strdup("abc\0def");
    check_strdup(large);

    copy = ft_strdup(src);
    CHECK(copy != NULL);
    CHECK(copy != src);
    CHECK(strcmp(copy, src) == 0);
    copy[0] = 'X';
    CHECK(src[0] == 'H');
    free(copy);
    puts("[OK] ft_strdup");
}

int main(void)
{
    puts("========== LIBASM MANDATORY ==========");
    test_strlen();
    test_strcpy();
    test_strcmp();
    test_write();
    test_read();
    test_strdup();
    printf("======================================\n");
    printf("All %u checks passed!\n", g_tests);
    return (EXIT_SUCCESS);
}
