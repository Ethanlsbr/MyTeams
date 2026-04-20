#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "protocol_codes.h"
#include "teams_db.h"

thread_t *get_thread_by_title(thread_t *threads, const char *title);
thread_t *get_thread_by_id(thread_t *threads, const char *id);
comment_t *get_comment_by_id(comment_t *comments, const char *id);
bool list_all_threads(thread_t *threads, int sockfd);
bool list_all_comments(comment_t *comments, int sockfd);

static int read_all_from_fd(int fd, char *buf, size_t size)
{
    ssize_t total = 0;
    ssize_t n = 0;

    while ((size_t)total < size - 1) {
        n = read(fd, buf + total, size - 1 - (size_t)total);
        if (n <= 0)
            break;
        total += n;
    }
    buf[total] = '\0';
    return (int)total;
}

Test(thread_utils, get_thread_helpers_find_expected_nodes)
{
    thread_t a = {0};
    thread_t b = {0};

    strcpy(a.title, "General");
    strcpy(a.id, "thread-A");
    a.next = &b;

    strcpy(b.title, "Random");
    strcpy(b.id, "thread-B");

    cr_assert_eq(get_thread_by_title(&a, "rAnDoM"), &b);
    cr_assert_eq(get_thread_by_id(&a, "THREAD-a"), &a);
    cr_assert_null(get_thread_by_id(&a, "missing"));
}

Test(comment_utils, get_comment_by_id_is_case_insensitive)
{
    comment_t a = {0};
    comment_t b = {0};

    strcpy(a.id, "comment-A");
    a.next = &b;
    strcpy(b.id, "comment-B");

    cr_assert_eq(get_comment_by_id(&a, "COMMENT-b"), &b);
    cr_assert_null(get_comment_by_id(&a, "comment-C"));
}

Test(thread_utils, list_all_threads_formats_protocol_output)
{
    int pipefd[2];
    char out[1024] = {0};
    thread_t t = {0};

    cr_assert_eq(pipe(pipefd), 0);
    strcpy(t.id, "thread-1");
    strcpy(t.author_id, "user-1");
    t.time = 1710000000;
    strcpy(t.title, "Title");
    strcpy(t.body, "Body");

    cr_assert_eq(list_all_threads(&t, pipefd[1]), true);
    close(pipefd[1]);

    read_all_from_fd(pipefd[0], out, sizeof(out));
    close(pipefd[0]);

    cr_assert(strstr(out, CODE_SUCCESS " \"thread-1\" \"user-1\"") != NULL);
    cr_assert(strstr(out, "\"Title\" \"Body\"\n") != NULL);
}

Test(comment_utils, list_all_comments_formats_protocol_output)
{
    int pipefd[2];
    char out[1024] = {0};
    comment_t c = {0};

    cr_assert_eq(pipe(pipefd), 0);
    strcpy(c.id, "comment-1");
    strcpy(c.author_id, "user-1");
    c.time = 1710000000;
    strcpy(c.content, "Message");

    cr_assert_eq(list_all_comments(&c, pipefd[1]), true);
    close(pipefd[1]);

    read_all_from_fd(pipefd[0], out, sizeof(out));
    close(pipefd[0]);

    cr_assert(strstr(out, CODE_SUCCESS " \"comment-1\" \"user-1\"") != NULL);
    cr_assert(strstr(out, "\"Message\"\n") != NULL);
}
