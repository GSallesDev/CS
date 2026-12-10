#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>


struct ListNode {
    size_t val; // size_t 
    struct ListNode *next;
};

struct ListNode* listnode_create(const size_t val) {
    struct ListNode* node = (struct ListNode*)malloc(sizeof(struct ListNode*));
    node->val = val;
    node->next = NULL;
}

#define listnode_link(from, to) (from)->next = (to)

struct ListNode* listnode_create_list(const size_t* arr, size_t size) {
    struct ListNode* begin = listnode_create(arr[0]);
    struct ListNode* current = begin;
    for (size_t index = 1; index < size; ++index) {
        current->next = listnode_create(arr[index]);
        current = current->next;
    }
    return begin;
}

#define listnode_destroy(node) do { free((node)); (node) = NULL;} while(0)

struct ListNode* listnode_inverse_ip(struct ListNode* begin) {
    struct ListNode* prev = NULL;
    struct ListNode* current = begin;
    struct ListNode* next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}

struct ListNode* listnode_copy(struct ListNode* head) {
    if (head == NULL) {
        return NULL;
    }

    struct ListNode* new_head = listnode_create(head->val);
    struct ListNode* current = new_head;

    head = head->next;

    while (head != NULL) {
        current->next = listnode_create(head->val);
        current = current->next;
        head = head->next;
    }
    return new_head;
}


struct ListNode* listnode_inverse(struct ListNode* begin) {
    return listnode_inverse_ip(
        listnode_copy(begin)
    );
}

struct ListNode* listnode_destroy_list(struct ListNode* begin) {
    struct ListNode* current = listnode_inverse_ip(begin);
    struct ListNode* next = NULL;

    while (current != NULL) {
        next = current->next;
        listnode_destroy(current);
        current = next;
    }
}

void listnode_print(struct ListNode* list) {
    struct ListNode* current = list;
    printf("[");
    while (current != NULL) {
        printf("%zu", current->val);
        current = current->next;
        if (current != NULL) printf(", ");
    }
    printf("]\n");
}

size_t listnode_list2number(struct ListNode* begin) {
    struct ListNode* current = listnode_inverse(begin);
    
    size_t n = 0;

    while (current != NULL) {
        n = n * 10 + current->val;
        current = current->next;
    }

    listnode_destroy_list(current);
    return n;
}

size_t number_at(size_t n, size_t k) {
    return ((size_t)floor(n / pow(10, k))) % 10;
}

size_t number_len(size_t n) {
    if (n == 0) return 1;
    return (size_t)floor(log10(fabs(n))) + 1;
}

struct ListNode* listnode_number2list(size_t num) {
    size_t size = number_len(num);

    struct ListNode* begin = listnode_create(number_at(num, 0));
    struct ListNode* current = begin;

    for (size_t i = 1; i < size; ++i) {
        current->next = listnode_create(number_at(num, i));
        current = current->next;
    }

    return begin;
}

struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    return listnode_number2list(
        listnode_list2number(l1) + listnode_list2number(l2) 
    );
}

#define listnode_list(arr) listnode_create_list((arr), sizeof((arr)) / sizeof((arr)[0]))
size_t main(void) {
    size_t l1[] = {9,9,9,9,9,9,9};
    size_t l2[] = {9,9,9,9};
    struct ListNode* l11 = listnode_list(l1);
    struct ListNode* l21 = listnode_list(l2);
    struct ListNode* out = addTwoNumbers(l11, l21);

    printf("l1 = ");
    listnode_print(l11);
    
    printf("l2 = ");
    listnode_print(l21);
    
    printf("out = ");
    listnode_print(out);

    listnode_destroy_list(l11);
    listnode_destroy_list(l21);
    listnode_destroy_list(out);
}
