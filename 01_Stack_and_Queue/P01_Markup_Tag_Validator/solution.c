/*
 * P01 : Mini-Markup Tag Validator          (Topic: Stack applications)
 * Reads text containing tags such as <b> ... </b>, <p>, <br/> from stdin and
 * checks that every tag is opened and closed in the correct (LIFO) order.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TAGS 1000
#define NAME_LEN 32
#define BUF_SIZE 20000

typedef struct {
    char name[MAX_TAGS][NAME_LEN];
    int  tagNo[MAX_TAGS];      /* serial number of the tag in the text */
    int  top;
} Stack;

static void init(Stack *s)           { s->top = -1; }
static int  isEmpty(const Stack *s)  { return s->top == -1; }
static int  push(Stack *s, const char *n, int no) {
    if (s->top == MAX_TAGS - 1) return 0;          /* overflow */
    s->top++;
    strcpy(s->name[s->top], n);
    s->tagNo[s->top] = no;
    return 1;
}
static void pop(Stack *s)            { s->top--; }

int main(void) {
    static char text[BUF_SIZE];
    size_t len = fread(text, 1, BUF_SIZE - 1, stdin);
    text[len] = '\0';

    Stack st;
    init(&st);
    int tagCount = 0, maxDepth = 0;

    for (size_t i = 0; i < len; i++) {
        if (text[i] != '<') continue;

        size_t j = i + 1;                       /* find matching '>' */
        while (j < len && text[j] != '>') j++;
        if (j >= len) {
            printf("INVALID: '<' at character %zu has no closing '>'\n", i + 1);
            return 0;
        }
        tagCount++;

        size_t k = i + 1;
        int closing = 0, selfClose = 0, n = 0;
        char name[NAME_LEN];
        if (text[k] == '/') { closing = 1; k++; }
        for (; k < j; k++) {
            if (text[k] == '/' && k == j - 1 && !closing) { selfClose = 1; break; }
            if (!isalnum((unsigned char)text[k]) || n >= NAME_LEN - 1) {
                printf("INVALID: tag #%d has an illegal name\n", tagCount);
                return 0;
            }
            name[n++] = (char)tolower((unsigned char)text[k]);
        }
        name[n] = '\0';
        if (n == 0) {
            printf("INVALID: tag #%d has an empty name\n", tagCount);
            return 0;
        }

        if (selfClose) { i = j; continue; }     /* <br/> needs no partner */

        if (!closing) {                          /* opening tag -> PUSH */
            if (!push(&st, name, tagCount)) {
                printf("INVALID: nesting deeper than %d levels\n", MAX_TAGS);
                return 0;
            }
            if (st.top + 1 > maxDepth) maxDepth = st.top + 1;
        } else {                                 /* closing tag -> POP */
            if (isEmpty(&st)) {
                printf("INVALID: tag #%d </%s> has no matching opening tag\n",
                       tagCount, name);
                return 0;
            }
            if (strcmp(st.name[st.top], name) != 0) {
                printf("INVALID: tag #%d </%s> does not match <%s> opened as tag #%d\n",
                       tagCount, name, st.name[st.top], st.tagNo[st.top]);
                return 0;
            }
            pop(&st);
        }
        i = j;
    }

    if (!isEmpty(&st)) {
        printf("INVALID: <%s> (tag #%d) is never closed\n",
               st.name[st.top], st.tagNo[st.top]);
        return 0;
    }
    printf("VALID: %d tags, maximum nesting depth %d\n", tagCount, maxDepth);
    return 0;
}
