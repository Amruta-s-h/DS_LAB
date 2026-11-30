

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct node {
    int data;
    struct node *prev, *next;
};

struct node* createNode(int value) {
    struct node* newNode = malloc(sizeof(struct node));
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void insertEnd(struct node** head, int value) {
    struct node* newNode = createNode(value);

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    struct node* temp = *head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

int isDecreasing(struct node* head) {
    while (head != NULL && head->next != NULL) {
        if (head->data < head->next->data)
            return 0;
        head = head->next;
    }
    return 1;
}

int process(struct node** head) {
    int pairs = 0;

    while (*head != NULL &&
           (*head)->next != NULL &&
           (*head)->next->next != NULL &&
           !isDecreasing(*head)) {

        struct node* temp = *head;
        struct node* minNode = NULL;
        int minSum = INT_MAX;

        while (temp->next != NULL) {
            int sum = temp->data + temp->next->data;

            if (sum < minSum) {
                minSum = sum;
                minNode = temp;
            }

            temp = temp->next;
        }

        minNode->data = minSum;

        struct node* del = minNode->next;
        minNode->next = del->next;

        if (del->next != NULL)
            del->next->prev = minNode;

        free(del);
        pairs++;
    }

    return pairs;
}

int getSize(struct node* head) {
    int count = 0;

    while (head != NULL) {
        count++;
        head = head->next;
    }

    return count;
}

void display(struct node* head) {
    while (head != NULL) {
        printf("%d", head->data);

        if (head->next != NULL)
            printf(" <-> ");

        head = head->next;
    }
    printf("\n");
}

int main() {
    struct node* head = NULL;
    int n, value;
    printf("enter the number of elements:");

    scanf("%d", &n);
    printf("enter values:");

    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        insertEnd(&head, value);
    }

    int pairs = process(&head);

    display(head);
    printf("Pairs replaced: %d\n", pairs);
    printf("Final size: %d\n", getSize(head));

    return 0;
}
