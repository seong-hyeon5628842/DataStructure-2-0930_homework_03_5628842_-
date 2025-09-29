#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TREE_SIZE 1000

char tree[MAX_TREE_SIZE]; // 배열 기반 이진트리 (1-indexed)

// ---------- 스택 ----------
typedef struct {
    int data[MAX_TREE_SIZE];
    int top;
} Stack;

void push(Stack* s, int val) { s->data[++(s->top)] = val; }
int pop(Stack* s) { return s->top >= 0 ? s->data[(s->top)--] : 0; }
int peek(Stack* s) { return s->top >= 0 ? s->data[s->top] : 0; }
int is_empty(Stack* s) { return s->top == -1; }

// ---------- 트리 파서 ----------
const char* parse_tree(const char* p, int idx) {
    while (*p == ' ') p++;
    if (*p == '(') {
        p++; // '(' 건너뜀
        while (*p == ' ') p++;

        // 현재 노드 문자
        if (isalpha(*p)) {
            tree[idx] = *p;
            p++;
        }

        // 왼쪽 자식
        while (*p == ' ') p++;
        if (*p == '(' || isalpha(*p)) {
            p = parse_tree(p, idx * 2);
        }

        // 오른쪽 자식
        while (*p == ' ') p++;
        if (*p == '(' || isalpha(*p)) {
            p = parse_tree(p, idx * 2 + 1);
        }

        while (*p == ' ') p++;
        if (*p == ')') p++; // 닫는 괄호
    }
    else if (isalpha(*p)) {
        tree[idx] = *p;
        p++;
    }
    return p;
}

// ---------- 반복적 순회 ----------
void iterative_preorder(int root) {
    Stack s; s.top = -1;
    push(&s, root);
    while (!is_empty(&s)) {
        int cur = pop(&s);
        if (cur == 0 || tree[cur] == 0) continue;
        printf("%c ", tree[cur]);
        push(&s, cur * 2 + 1); // 오른쪽
        push(&s, cur * 2);     // 왼쪽
    }
}

void iterative_inorder(int root) {
    Stack s; s.top = -1;
    int cur = root;
    while (!is_empty(&s) || (cur != 0 && tree[cur] != 0)) {
        while (cur != 0 && tree[cur] != 0) {
            push(&s, cur);
            cur = cur * 2;
        }
        if (!is_empty(&s)) {
            cur = pop(&s);
            printf("%c ", tree[cur]);
            cur = cur * 2 + 1;
        }
    }
}

void iterative_postorder(int root) {
    Stack s; s.top = -1;
    int last_visited = 0;
    int cur = root;

    while (!is_empty(&s) || (cur != 0 && tree[cur] != 0)) {
        if (cur != 0 && tree[cur] != 0) {
            push(&s, cur);
            cur = cur * 2;
        }
        else {
            int peek_node = peek(&s);
            int right = peek_node * 2 + 1;
            if (right != 0 && tree[right] != 0 && last_visited != right) {
                cur = right;
            }
            else {
                printf("%c ", tree[peek_node]);
                last_visited = pop(&s);
                cur = 0;
            }
        }
    }
}

// ---------- 메인 ----------
int main() {
    char input[1000];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    memset(tree, 0, sizeof(tree));
    parse_tree(input, 1);

    printf("pre-order: ");
    iterative_preorder(1);
    printf("\n");

    printf("in-order: ");
    iterative_inorder(1);
    printf("\n");

    printf("post-order: ");
    iterative_postorder(1);
    printf("\n");

    return 0;
}
