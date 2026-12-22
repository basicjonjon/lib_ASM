#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>
#include <stdint.h>
#include <limits.h>

#ifdef USE_LIBASM_HEADER
# include "libasm.h"
#else
typedef struct s_list
{
    void            *data;
    struct s_list   *next;
} t_list;

int     ft_atoi_base(char *str, char *base);
void    ft_list_push_front(t_list **begin_list, void *data);
int     ft_list_size(t_list *begin_list);
void 	ft_list_sort(t_list **begin_list,
                  int (*cmp)(void *, void *));
void 	ft_list_remove_if(t_list **begin_list,
                       void *data_ref,
                       int (*cmp)(void *, void *),
                       void (*free_fct)(void *));
#endif

#define LENGTH(a) (sizeof(a) / sizeof((a)[0]))
#define MAX_NODES 256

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
/*                        ft_atoi_base                              */
/* ================================================================ */

typedef struct s_atoi_test
{
    const char *name;
    const char *str;
    const char *base;
    int        expected;
} t_atoi_test;

static const t_atoi_test g_atoi_tests[] = {
    {"decimal", "42", "0123456789", 42},
    {"zero", "0", "0123456789", 0},
    {"negative zero", "-0", "0123456789", 0},
    {"leading zeros", "00042", "0123456789", 42},
    {"positive sign", "+42", "0123456789", 42},
    {"negative sign", "-42", "0123456789", -42},
    {"two minus signs", "--42", "0123456789", 42},
    {"three minus signs", "---42", "0123456789", -42},
    {"mixed signs (positive)", "+--+42", "0123456789", 42},
    {"mixed signs (negative)", "-++42", "0123456789", -42},
    {"only signs", "-+-", "0123456789", 0},
    {"empty string", "", "0123456789", 0},
    {"only whitespace", " \t\n\v\f\r", "0123456789", 0},
    {"leading spaces", "    42", "0123456789", 42},
    {"leading tabs", "\t\t42", "0123456789", 42},
    {"all six whitespace types", " \t\n\v\f\r-42", "0123456789", -42},
    {"space inside number", "42 99", "0123456789", 42},
    {"tab inside number", "42\t99", "0123456789", 42},
    {"whitespace after sign", "- 42", "0123456789", 0},
    {"whitespace between signs", "- +42", "0123456789", 0},
    {"invalid first digit", "abc", "0123456789", 0},
    {"stop at invalid character", "42abc", "0123456789", 42},
    {"negative then invalid character", "-42abc", "0123456789", -42},
    {"negative then whitespace", "-42 99", "0123456789", -42},
    {"sign after number", "42-12", "0123456789", 42},
    {"binary", "010101", "01", 21},
    {"binary negative", "-101101", "01", -45},
    {"invalid binary digit", "10102", "01", 10},
    {"octal", "123", "01234567", 83},
    {"hex uppercase", "2A", "0123456789ABCDEF", 42},
    {"hex lowercase", "ff", "0123456789abcdef", 255},
    {"hex case-sensitive", "2a", "0123456789ABCDEF", 2},
    {"custom base", "bab", "ab", 5},
    {"reversed decimal base", "98", "9876543210", 1},
    {"punctuation base", "!?!!", "?!", 11},
    {"base with 36 digits", "zz", "0123456789abcdefghijklmnopqrstuvwxyz", 1295},
    {"bytes above ASCII 127", "\xFE\xFF\xFE", "\xFF\xFE", 5},
    {"INT_MAX", "2147483647", "0123456789", INT_MAX},
    {"INT_MIN", "-2147483648", "0123456789", INT_MIN},
    {"INT_MAX in hex", "7fffffff", "0123456789abcdef", INT_MAX},
    {"INT_MIN in hex", "-80000000", "0123456789abcdef", INT_MIN},
    {"invalid base: empty", "42", "", 0},
    {"invalid base: one character", "1", "1", 0},
    {"invalid base: adjacent duplicate", "10", "011", 0},
    {"invalid base: distant duplicate", "10", "01234567890", 0},
    {"invalid base: plus", "10", "01+", 0},
    {"invalid base: minus", "10", "01-", 0},
    {"invalid base: space", "10", "01 ", 0},
    {"invalid base: tab", "10", "01\t", 0},
    {"invalid base: newline", "10", "01\n", 0},
    {"invalid base: vertical tab", "10", "01\v", 0},
    {"invalid base: form feed", "10", "01\f", 0},
    {"invalid base: carriage return", "10", "01\r", 0},
    {"invalid base even with valid-looking input", "123", "01234456789", 0}
};

static size_t g_atoi_index;

static int test_atoi(void)
{
    const t_atoi_test *test = &g_atoi_tests[g_atoi_index];
    char str[128];
    char base[128];
    int result;

    strcpy(str, test->str);
    strcpy(base, test->base);
    result = ft_atoi_base(str, base);
    if (result != test->expected)
    {
        fprintf(stderr, "    expected %d, got %d\n", test->expected, result);
        return (0);
    }
    CHECK(strcmp(str, test->str) == 0);
    CHECK(strcmp(base, test->base) == 0);
    return (1);
}

/* ================================================================ */
/*                     Independent C list helpers                   */
/* ================================================================ */

/* Never use one bonus function to build fixtures for another one. */
static void *xmalloc(size_t size)
{
    void *ptr = malloc(size);

    if (ptr == NULL)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return (ptr);
}

static t_list *new_node(void *data)
{
    t_list *node = xmalloc(sizeof(*node));

    node->data = data;
    node->next = NULL;
    return (node);
}

static t_list *make_int_list(const int *values, size_t count)
{
    t_list *head = NULL;
    t_list **tail = &head;
    size_t i = 0;

    while (i < count)
    {
        int *data = xmalloc(sizeof(*data));

        *data = values[i++];
        *tail = new_node(data);
        tail = &(*tail)->next;
    }
    return (head);
}

static void destroy_list(t_list *head, int free_data)
{
    while (head != NULL)
    {
        t_list *next = head->next;

        if (free_data)
            free(head->data);
        free(head);
        head = next;
    }
}

/* Bounded traversal: an extra node or cycle also fails the test. */
static int check_int_list(t_list *head, const int *expected, size_t count)
{
    size_t i = 0;

    while (i < count)
    {
        if (head == NULL || head->data == NULL)
        {
            fprintf(stderr, "    missing node/data at index %zu\n", i);
            return (0);
        }
        if (*(int *)head->data != expected[i])
        {
            fprintf(stderr, "    node %zu: expected %d, got %d\n",
                i, expected[i], *(int *)head->data);
            return (0);
        }
        head = head->next;
        ++i;
    }
    if (head != NULL)
    {
        fprintf(stderr, "    extra node or cycle after %zu nodes\n", count);
        return (0);
    }
    return (1);
}

/* Returns non-normalized values to check that ASM tests the sign, not +/-1. */
static int cmp_int(void *a, void *b)
{
    int x = *(int *)a;
    int y = *(int *)b;

    if (x < y)
        return (-9);
    if (x > y)
        return (7);
    return (0);
}

static int cmp_int_desc(void *a, void *b)
{
    return (cmp_int(b, a));
}

static int cmp_string(void *a, void *b)
{
    return (strcmp(a, b));
}

static int cmp_qsort(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;

    return ((x > y) - (x < y));
}

/* ================================================================ */
/*                     ft_list_push_front                           */
/* ================================================================ */

static int test_push_empty(void)
{
    t_list *head = NULL;
    int value = 42;

    ft_list_push_front(&head, &value);
    CHECK(head != NULL);
    CHECK(head->data == &value);
    CHECK(head->next == NULL);
    destroy_list(head, 0);
    return (1);
}

static int test_push_existing(void)
{
    int values[] = {4, 8, 15, 16, 23, 42};
    t_list *head = make_int_list(values, LENGTH(values));
    t_list *old_head = head;
    int inserted = -7;
    int expected[] = {-7, 4, 8, 15, 16, 23, 42};

    ft_list_push_front(&head, &inserted);
    CHECK(head != NULL && head != old_head);
    CHECK(head->data == &inserted);
    CHECK(head->next == old_head);
    CHECK(check_int_list(head, expected, LENGTH(expected)));
    free(head);
    destroy_list(old_head, 1);
    return (1);
}

static int test_push_many(void)
{
    int values[128];
    t_list *head = NULL;
    size_t i;

    for (i = 0; i < LENGTH(values); ++i)
    {
        t_list *old_head = head;

        values[i] = (int)i;
        ft_list_push_front(&head, &values[i]);
        CHECK(head != NULL && head != old_head);
        CHECK(head->data == &values[i]);
        CHECK(head->next == old_head);
    }
    t_list *cur = head;

    for (i = LENGTH(values); i > 0; --i)
    {
        CHECK(cur != NULL && cur->data == &values[i - 1]);
        cur = cur->next;
    }
    CHECK(cur == NULL);
    destroy_list(head, 0);
    return (1);
}

static int test_push_null_data(void)
{
    t_list *head = NULL;

    ft_list_push_front(&head, NULL);
    CHECK(head != NULL);
    CHECK(head->data == NULL);
    CHECK(head->next == NULL);
    destroy_list(head, 0);
    return (1);
}

/* ================================================================ */
/*                         ft_list_size                             */
/* ================================================================ */

static int test_size_empty(void)
{
    CHECK(ft_list_size(NULL) == 0);
    return (1);
}

static int test_size_one(void)
{
    t_list *head = new_node(NULL);

    CHECK(ft_list_size(head) == 1);
    CHECK(head->data == NULL && head->next == NULL);
    destroy_list(head, 0);
    return (1);
}

static int test_size_many(void)
{
    int values[128];
    t_list *head;
    t_list *cur;
    size_t i;

    for (i = 0; i < LENGTH(values); ++i)
        values[i] = (int)i;
    head = make_int_list(values, LENGTH(values));
    CHECK(ft_list_size(head) == (int)LENGTH(values));
    cur = head;
    for (i = 0; i < LENGTH(values); ++i)
    {
        CHECK(cur != NULL);
        CHECK(ft_list_size(cur) == (int)(LENGTH(values) - i));
        cur = cur->next;
    }
    CHECK(cur == NULL);
    CHECK(check_int_list(head, values, LENGTH(values)));
    destroy_list(head, 1);
    return (1);
}

/* ================================================================ */
/*                         ft_list_sort                             */
/* ================================================================ */

typedef struct s_sort_test
{
    const char *name;
    int values[16];
    size_t count;
    int descending;
} t_sort_test;

static const t_sort_test g_sort_tests[] = {
    {"empty list", {0}, 0, 0},
    {"one node", {42}, 1, 0},
    {"two nodes, ordered", {1, 2}, 2, 0},
    {"two nodes, reversed", {2, 1}, 2, 0},
    {"already sorted", {-5, -2, 0, 4, 42}, 5, 0},
    {"reverse order", {9, 8, 7, 6, 5, 4, 3, 2, 1}, 9, 0},
    {"duplicates", {3, 8, 3, 4, 8, 3, 0}, 7, 0},
    {"all equal", {5, 5, 5, 5, 5}, 5, 0},
    {"negative and positive integers", {-4, 3, -9, 0, 4, -1}, 6, 0},
    {"INT_MIN and INT_MAX", {INT_MAX, 0, INT_MIN, -1, 1}, 5, 0},
    {"descending comparator", {3, -1, 9, 1, 9, 0}, 6, 1}
};

static size_t g_sort_index;

/* Check that sorting keeps the original nodes AND original data pointers.
 * It may swap data pointers or relink nodes; both approaches are accepted.
 */
static int check_sort_identity(t_list *head, t_list **nodes, void **data,
    size_t count)
{
    unsigned char seen_nodes[MAX_NODES] = {0};
    unsigned char seen_data[MAX_NODES] = {0};
    size_t i;
    size_t j;

    for (i = 0; i < count; ++i)
    {
        CHECK(head != NULL);
        for (j = 0; j < count && head != nodes[j]; ++j)
            ;
        CHECK(j < count && !seen_nodes[j]);
        seen_nodes[j] = 1;
        for (j = 0; j < count && head->data != data[j]; ++j)
            ;
        CHECK(j < count && !seen_data[j]);
        seen_data[j] = 1;
        head = head->next;
    }
    CHECK(head == NULL);
    return (1);
}

static int sort_int_values(const int *values, size_t count, int descending)
{
    int expected[MAX_NODES];
    t_list *nodes[MAX_NODES];
    void *data[MAX_NODES];
    t_list *head;
    t_list *cur;
    size_t i;

    CHECK(count <= MAX_NODES);
    memcpy(expected, values, count * sizeof(*values));
    qsort(expected, count, sizeof(*expected), cmp_qsort);
    if (descending)
    {
        for (i = 0; i < count / 2; ++i)
        {
            int tmp = expected[i];

            expected[i] = expected[count - 1 - i];
            expected[count - 1 - i] = tmp;
        }
    }
    head = make_int_list(values, count);
    cur = head;
    for (i = 0; i < count; ++i)
    {
        nodes[i] = cur;
        data[i] = cur->data;
        cur = cur->next;
    }
    ft_list_sort(&head, descending ? cmp_int_desc : cmp_int);
    CHECK(check_sort_identity(head, nodes, data, count));
    CHECK(check_int_list(head, expected, count));
    destroy_list(head, 1);
    return (1);
}

static int test_sort(void)
{
    const t_sort_test *test = &g_sort_tests[g_sort_index];

    return (sort_int_values(test->values, test->count, test->descending));
}

static int test_sort_large(void)
{
    int values[128];
    size_t i;
    unsigned int random = 42;

    for (i = 0; i < LENGTH(values); ++i)
    {
        random = random * 1664525u + 1013904223u;
        values[i] = (int)(random % 101u) - 50;
    }
    return (sort_int_values(values, LENGTH(values), 0));
}

static int test_sort_strings(void)
{
    char *values[] = {"zebra", "banana", "", "apple", "Apple", "banana"};
    const char *expected[] = {"", "Apple", "apple", "banana", "banana", "zebra"};
    t_list *head = NULL;
    t_list **tail = &head;
    t_list *cur;
    size_t i;

    for (i = 0; i < LENGTH(values); ++i)
    {
        *tail = new_node(values[i]);
        tail = &(*tail)->next;
    }
    ft_list_sort(&head, cmp_string);
    cur = head;
    for (i = 0; i < LENGTH(expected); ++i)
    {
        CHECK(cur != NULL && cur->data != NULL);
        CHECK(strcmp(cur->data, expected[i]) == 0);
        cur = cur->next;
    }
    CHECK(cur == NULL);
    destroy_list(head, 0);
    return (1);
}

/* ================================================================ */
/*                        ft_list_remove_if                          */
/* ================================================================ */

typedef struct s_remove_test
{
    const char *name;
    int values[16];
    size_t count;
    int ref;
} t_remove_test;

static const t_remove_test g_remove_tests[] = {
    {"empty list", {0}, 0, 42},
    {"one node matches", {42}, 1, 42},
    {"one node does not match", {1}, 1, 42},
    {"remove first node", {42, 1, 2}, 3, 42},
    {"remove middle node", {1, 42, 2}, 3, 42},
    {"remove last node", {1, 2, 42}, 3, 42},
    {"remove consecutive head nodes", {42, 42, 1, 2}, 4, 42},
    {"remove consecutive middle nodes", {1, 42, 42, 2}, 4, 42},
    {"remove consecutive tail nodes", {1, 2, 42, 42}, 4, 42},
    {"remove alternating nodes", {42, 1, 42, 2, 42, 3, 42}, 7, 42},
    {"remove all nodes", {42, 42, 42, 42}, 4, 42},
    {"remove no nodes", {1, 2, 3, 4}, 4, 42},
    {"remove negative integers", {-1, -2, -1, 0, -1}, 5, -1},
    {"remove zeros", {0, 1, 0, 2, 0}, 5, 0}
};

static size_t g_remove_index;

/* Track callback use independently of list traversal. Addresses are stored
 * as integers so no freed pointer needs to be dereferenced or compared.
 */
static uintptr_t g_expected_free[MAX_NODES];
static unsigned char g_freed[MAX_NODES];
static size_t g_expected_count;
static size_t g_callback_count;
static int g_bad_free;

static void reset_free_tracker(void)
{
    memset(g_freed, 0, sizeof(g_freed));
    g_expected_count = 0;
    g_callback_count = 0;
    g_bad_free = 0;
}

static void tracked_free(void *ptr)
{
    size_t i;

    ++g_callback_count;
    for (i = 0; i < g_expected_count; ++i)
    {
        if ((uintptr_t)ptr == g_expected_free[i])
        {
            if (g_freed[i])
            {
                g_bad_free = 1;
                return;
            }
            g_freed[i] = 1;
            free(ptr);
            return;
        }
    }
    /* Wrong pointer (e.g. node instead of node->data): don't free it. */
    g_bad_free = 1;
}

static int check_free_tracker(void)
{
    size_t i;

    CHECK(!g_bad_free);
    CHECK(g_callback_count == g_expected_count);
    for (i = 0; i < g_expected_count; ++i)
        CHECK(g_freed[i] == 1);
    return (1);
}

static int remove_int_values(const int *values, size_t count, int ref)
{
    t_list *head;
    t_list *cur;
    t_list *survivors[MAX_NODES];
    void *survivor_data[MAX_NODES];
    int expected[MAX_NODES];
    size_t kept = 0;
    size_t i;

    CHECK(count <= MAX_NODES);
    reset_free_tracker();
    head = make_int_list(values, count);
    cur = head;
    for (i = 0; i < count; ++i)
    {
        if (values[i] == ref)
            g_expected_free[g_expected_count++] = (uintptr_t)cur->data;
        else
        {
            survivors[kept] = cur;
            survivor_data[kept] = cur->data;
            expected[kept++] = values[i];
        }
        cur = cur->next;
    }
    ft_list_remove_if(&head, &ref, cmp_int, tracked_free);
    CHECK(check_free_tracker());
    cur = head;
    for (i = 0; i < kept; ++i)
    {
        CHECK(cur != NULL && cur == survivors[i]);
        CHECK(cur->data == survivor_data[i]);
        cur = cur->next;
    }
    CHECK(cur == NULL);
    CHECK(check_int_list(head, expected, kept));
    destroy_list(head, 1);
    return (1);
}

static int test_remove(void)
{
    const t_remove_test *test = &g_remove_tests[g_remove_index];

    return (remove_int_values(test->values, test->count, test->ref));
}

static int test_remove_large(void)
{
    int values[128];
    size_t i;

    for (i = 0; i < LENGTH(values); ++i)
        values[i] = (int)(i % 5);
    return (remove_int_values(values, LENGTH(values), 3));
}

static int test_remove_strings(void)
{
    const char *values[] = {"42", "hello", "42", "world", "42", "42"};
    const char *expected[] = {"hello", "world"};
    char ref[] = "42";
    t_list *head = NULL;
    t_list **tail = &head;
    t_list *cur;
    size_t i;

    reset_free_tracker();
    for (i = 0; i < LENGTH(values); ++i)
    {
        char *data = xmalloc(strlen(values[i]) + 1);

        strcpy(data, values[i]);
        *tail = new_node(data);
        tail = &(*tail)->next;
        if (strcmp(data, ref) == 0)
            g_expected_free[g_expected_count++] = (uintptr_t)data;
    }
    ft_list_remove_if(&head, ref, cmp_string, tracked_free);
    CHECK(check_free_tracker());
    cur = head;
    for (i = 0; i < LENGTH(expected); ++i)
    {
        CHECK(cur != NULL && cur->data != NULL);
        CHECK(strcmp(cur->data, expected[i]) == 0);
        cur = cur->next;
    }
    CHECK(cur == NULL);
    destroy_list(head, 1);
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
        else if (!strcmp(argv[i], "all") || !strcmp(argv[i], "atoi")
            || !strcmp(argv[i], "push") || !strcmp(argv[i], "size")
            || !strcmp(argv[i], "sort") || !strcmp(argv[i], "remove"))
            group = argv[i];
        else
        {
            fprintf(stderr, "Usage: %s [all|atoi|push|size|sort|remove]"
                " [--direct]\n", argv[0]);
            return (EXIT_FAILURE);
        }
    }
    if (selected(group, "atoi"))
    {
        printf("\n=== ft_atoi_base ===\n");
        for (g_atoi_index = 0; g_atoi_index < LENGTH(g_atoi_tests); ++g_atoi_index)
            run_test(g_atoi_tests[g_atoi_index].name, test_atoi);
    }
    if (selected(group, "push"))
    {
        printf("\n=== ft_list_push_front ===\n");
        run_test("push to empty list", test_push_empty);
        run_test("push to existing list", test_push_existing);
        run_test("128 consecutive pushes", test_push_many);
        run_test("NULL data", test_push_null_data);
    }
    if (selected(group, "size"))
    {
        printf("\n=== ft_list_size ===\n");
        run_test("empty list", test_size_empty);
        run_test("one node with NULL data", test_size_one);
        run_test("128 nodes and every suffix", test_size_many);
    }
    if (selected(group, "sort"))
    {
        printf("\n=== ft_list_sort ===\n");
        for (g_sort_index = 0; g_sort_index < LENGTH(g_sort_tests); ++g_sort_index)
            run_test(g_sort_tests[g_sort_index].name, test_sort);
        run_test("128 pseudo-random integers", test_sort_large);
        run_test("strings (strcmp)", test_sort_strings);
    }
    if (selected(group, "remove"))
    {
        printf("\n=== ft_list_remove_if ===\n");
        for (g_remove_index = 0; g_remove_index < LENGTH(g_remove_tests);
            ++g_remove_index)
            run_test(g_remove_tests[g_remove_index].name, test_remove);
        run_test("128 nodes", test_remove_large);
        run_test("strings (strcmp)", test_remove_strings);
    }
    printf("\n=== Results ===\n");
    printf("Passed: %u/%u | Failed: %u\n",
        g_passed, g_passed + g_failed, g_failed);
    return (g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE);
}
