#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct Product {
    int id;
    char name[30];
    int quantity;
    float price;
    struct Product *next;
};

struct Product *head = NULL;

void addProduct() {
    struct Product *newNode, *temp;

    newNode = (struct Product*)malloc(sizeof(struct Product));

    printf("Enter Product ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Product Name: ");
    scanf("%s", newNode->name);

    printf("Enter Price: ");
    scanf("%f", &newNode->price);

    printf("Enter Quantity: ");
    scanf("%d", &newNode->quantity);

    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("\nProduct Added Successfully!\n");
}

void displayProducts() {
    struct Product *temp = head;

    if (temp == NULL) {
        printf("No Products Available!\n");
        return;
    }

    printf("\nID\tName\tPrice\tQuantity\n");

    while (temp != NULL) {
        printf("%d\t%s\t%.2f\t%d\n",
        temp->id, temp->name,
        temp->price, temp->quantity);

        temp = temp->next;
    }
}

void searchProduct() {
    int id, found = 0;
    struct Product *temp = head;

    printf("Enter Product ID to Search: ");
    scanf("%d", &id);

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nProduct Found!\n");
            printf("Name: %s\n", temp->name);
            printf("Price: %.2f\n", temp->price);
            printf("Quantity: %d\n", temp->quantity);
            found = 1;
            break;
        }
        temp = temp->next;
    }

    if (found == 0)
        printf("Product Not Found!\n");
}

void sortProducts() {
    struct Product *i, *j;
    int id, quantity;
    float price;
    char name[30];

    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {

            if (i->price > j->price) {
                id = i->id;
                i->id = j->id;
                j->id = id;

                strcpy(name, i->name);
                strcpy(i->name, j->name);
                strcpy(j->name, name);

                price = i->price;
                i->price = j->price;
                j->price = price;

                quantity = i->quantity;
                i->quantity = j->quantity;
                j->quantity = quantity;
            }
        }
    }

    printf("\nProducts Sorted by Price!\n");
    displayProducts();
}

void generateBill() {
    int id, qty;
    float total;
    struct Product *temp = head;

    printf("Enter Product ID: ");
    scanf("%d", &id);

    while (temp != NULL && temp->id != id)
        temp = temp->next;

    if (temp == NULL) {
        printf("Product Not Found!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &qty);

    if (qty <= 0 || qty > temp->quantity) {
        printf("Insufficient Stock!\n");
        return;
    }

    total = qty * temp->price;
    temp->quantity -= qty;

    printf("\n------ BILL ------\n");
    printf("Product: %s\n", temp->name);
    printf("Quantity: %d\n", qty);
    printf("Total Amount: Rs. %.2f\n", total);
    printf("------------------\n");
}

int main() {
    int choice;

    do {
        printf("\n===== SUPERMARKET SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Sort Products\n");
        printf("5. Generate Bill\n");
        printf("6. Exit\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addProduct(); break;
            case 2: displayProducts(); break;
            case 3: searchProduct(); break;
            case 4: sortProducts(); break;
            case 5: generateBill(); break;
            case 6: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while (choice != 6);

    return 0;
}