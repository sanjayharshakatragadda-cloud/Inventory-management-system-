#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Product {
    long long id;
    char name[50];
    float price;
    char quantity[20];
    struct Product* next;
};

struct Product* head = NULL;

// ---------------- VALIDATION ----------------

int isValidID(char idStr[]) {

    int len = strlen(idStr);

    if (len < 8 || len > 10)
        return 0;

    for (int i = 0; i < len; i++) {

        if (!isdigit(idStr[i]))
            return 0;
    }

    return 1;
}

int isValidName(char name[]) {

    if (strlen(name) == 0)
        return 0;

    for (int i = 0; name[i] != '\0'; i++) {

        if (!isalpha(name[i]) && name[i] != ' ')
            return 0;
    }

    return 1;
}

int isValidQuantity(char str[]) {

    if (strlen(str) == 0)
        return 0;

    for (int i = 0; str[i] != '\0'; i++) {

        if (!isdigit(str[i]))
            return 0;
    }

    return 1;
}

// ---------------- FILE HANDLING ----------------

void saveToFile() {

    FILE *fp = fopen("inventory.txt", "w");

    if (fp == NULL) {

        printf("Error opening file!\n");
        return;
    }

    struct Product* temp = head;

    while (temp != NULL) {

        fprintf(fp,
                "%lld,%s,%.2f,%s\n",
                temp->id,
                temp->name,
                temp->price,
                temp->quantity);

        temp = temp->next;
    }

    fclose(fp);
}

void loadFromFile() {

    FILE *fp = fopen("inventory.txt", "r");

    if (fp == NULL) {

        printf("No existing file found. Starting fresh.\n");
        return;
    }

    struct Product temp;

    while (fscanf(fp,
                  "%lld,%49[^,],%f,%19[^\n]\n",
                  &temp.id,
                  temp.name,
                  &temp.price,
                  temp.quantity) == 4) {

        struct Product* newNode =
            (struct Product*)malloc(sizeof(struct Product));

        if (newNode == NULL) {

            printf("Memory allocation failed!\n");
            fclose(fp);
            return;
        }

        *newNode = temp;

        newNode->next = head;
        head = newNode;
    }

    fclose(fp);
}

// ---------------- ADD PRODUCT ----------------

void addProduct() {

    struct Product* newNode =
        (struct Product*)malloc(sizeof(struct Product));

    if (newNode == NULL) {

        printf("Memory allocation failed!\n");
        return;
    }

    char idStr[20];

    // ---------- PRODUCT ID ----------

    while (1) {

        printf("Enter Product ID (8-10 digits): ");
        scanf("%s", idStr);

        if (isValidID(idStr)) {

            newNode->id = atoll(idStr);
            break;
        }
        else {

            printf("Invalid ID!\n");
        }
    }

    getchar();

    // ---------- PRODUCT NAME ----------

    while (1) {

        printf("Enter Product Name: ");

        fgets(newNode->name,
              sizeof(newNode->name),
              stdin);

        newNode->name[strcspn(newNode->name, "\n")] = '\0';

        if (isValidName(newNode->name))
            break;
        else
            printf("Invalid name! Only letters and spaces allowed.\n");
    }

    // ---------- PRICE ----------

    while (1) {

        printf("Enter Price: ");

        if (scanf("%f", &newNode->price) != 1 ||
            newNode->price <= 0) {

            printf("Invalid price!\n");

            while (getchar() != '\n');
        }
        else {

            break;
        }
    }

    getchar();

    // ---------- QUANTITY ----------

    while (1) {

        printf("Enter Quantity: ");

        fgets(newNode->quantity,
              sizeof(newNode->quantity),
              stdin);

        newNode->quantity[strcspn(newNode->quantity, "\n")] = '\0';

        if (isValidQuantity(newNode->quantity))
            break;
        else
            printf("Invalid quantity! Only numbers allowed.\n");
    }

    // ---------- INSERT NODE ----------

    newNode->next = head;
    head = newNode;

    saveToFile();

    printf("Product added successfully!\n");
}

// ---------------- DISPLAY PRODUCTS ----------------

void displayProducts() {

    struct Product* temp = head;

    if (temp == NULL) {

        printf("No products available.\n");
        return;
    }

    printf("\nPRODUCT NAME\t\tQUANTITY\tPRICE\n");
    printf("----------------------------------------------------------\n");

    while (temp != NULL) {

        printf("%-20s %-15s %.2f\n",
               temp->name,
               temp->quantity,
               temp->price);

        temp = temp->next;
    }
}

// ---------------- SEARCH PRODUCT ----------------

void searchProduct() {

    char idStr[20];

    while (1) {

        printf("Enter Product ID to search: ");
        scanf("%s", idStr);

        if (isValidID(idStr))
            break;
        else
            printf("Invalid ID!\n");
    }

    long long id = atoll(idStr);

    struct Product* temp = head;

    while (temp != NULL) {

        if (temp->id == id) {

            printf("\nPRODUCT NAME\t\tQUANTITY\tPRICE\n");
            printf("----------------------------------------------------------\n");

            printf("%-20s %-15s %.2f\n",
                   temp->name,
                   temp->quantity,
                   temp->price);

            return;
        }

        temp = temp->next;
    }

    printf("Product not found.\n");
}

// ---------------- DELETE PRODUCT ----------------

void deleteProduct() {

    char idStr[20];

    while (1) {

        printf("Enter Product ID to delete: ");
        scanf("%s", idStr);

        if (isValidID(idStr))
            break;
        else
            printf("Invalid ID!\n");
    }

    long long id = atoll(idStr);

    struct Product *temp = head;
    struct Product *prev = NULL;

    while (temp != NULL && temp->id != id) {

        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {

        printf("Product not found.\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    saveToFile();

    printf("Product deleted successfully!\n");
}

// ---------------- MAIN ----------------

int main() {

    int choice;

    loadFromFile();

    while (1) {

        printf("\n=========== INVENTORY MENU ===========\n");

        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Delete Product\n");
        printf("5. Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("Invalid input!\n");

            while (getchar() != '\n');

            continue;
        }

        switch (choice) {

            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                deleteProduct();
                break;

            case 5:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
