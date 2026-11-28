#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

void insert_front(Node **head, int value) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (!new_node) return;
    new_node->data = value;
    new_node->next = *head;
    *head = new_node;
}

void delete_value(Node **head, int target) {
    Node *curr = *head;
    Node *prev = NULL;

    while (curr != NULL && curr->data != target) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) return; // Target not found

    if (prev == NULL) {
        *head = curr->next; // Target was the head node
    } else {
        prev->next = curr->next;
    }
    free(curr);
}

void print_and_free(Node *head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        Node *temp = head;
        head = head->next;
        free(temp);
    }
    printf("NULL\n");
}

int main() {
    Node *head = NULL;
    insert_front(&head, 30);
    insert_front(&head, 20);
    insert_front(&head, 10);

    delete_value(&head, 20);
    print_and_free(head); // Output: 10 -> 30 -> NULL
    return 0;
}