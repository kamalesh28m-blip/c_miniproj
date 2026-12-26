#include <stdio.h>
#include <stdlib.h>

// Structure for a product in the store
struct Product {
    int id;
    char name[30];
    float price;
    int qty;
};

// Structure for an item in a customer's bill
struct BillItem {
    char name[30];
    int qty;
    float price;
    float total;
};

// 1. Add a new product to products.txt
void addProduct() {
    struct Product p;
    FILE *fp = fopen("products.txt", "a");
    if (fp == NULL) {
        printf("Cannot open file!\n");
        return;
    }

    printf("\nEnter Product ID: ");
    scanf("%d", &p.id);
    printf("Enter Product Name (single word): ");
    scanf("%29s", p.name);
    printf("Enter Price: ");
    scanf("%f", &p.price);
    printf("Enter Quantity: ");
    scanf("%d", &p.qty);

    fprintf(fp, "%d %s %.2f %d\n", p.id, p.name, p.price, p.qty);
    fclose(fp);

    printf("Product added successfully!\n");
}

// 2. Display all products from products.txt
void viewProducts() {
    struct Product p;
    FILE *fp = fopen("products.txt", "r");
    if (fp == NULL) {
        printf("\nNo products found!\n");
        return;
    }

    printf("\n--- Product List ---\n");
    printf("ID\tName\t\tPrice\tQty\n");
    printf("------------------------------------\n");
    while (fscanf(fp, "%d %29s %f %d", &p.id, p.name, &p.price, &p.qty) == 4) {
        printf("%d\t%-15s\t%.2f\t%d\n", p.id, p.name, p.price, p.qty);
    }

    fclose(fp);
}

// 3. Create a bill and save it to bills.txt
void createBill() {
    struct Product list[100];
    int count = 0;

    // Load all products from products.txt
    FILE *fp = fopen("products.txt", "r");
    if (fp == NULL) {
        printf("\nNo products available for billing!\n");
        return;
    }
    while (count < 100 && fscanf(fp, "%d %29s %f %d",
           &list[count].id, list[count].name, &list[count].price, &list[count].qty) == 4) {
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("\nInventory is empty!\n");
        return;
    }

    char customer[30];
    printf("\nEnter Customer Name (single word): ");
    scanf("%29s", customer);

    struct BillItem bill[50];
    int billCount = 0;
    float grandTotal = 0;
    int id, qty;

    while (billCount < 50) {
        printf("\n--- Available Products ---\n");
        printf("ID\tName\t\tPrice\tQty\n");
        for (int i = 0; i < count; i++) {
            printf("%d\t%-15s\t%.2f\t%d\n", list[i].id, list[i].name, list[i].price, list[i].qty);
        }

        printf("\nEnter Product ID to buy (0 to finish): ");
        scanf("%d", &id);

        if (id == 0) {
            break;
        }

        int found = -1;
        for (int i = 0; i < count; i++) {
            if (list[i].id == id) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            printf("Product not found!\n");
            continue;
        }

        printf("Enter Quantity: ");
        scanf("%d", &qty);

        if (qty <= 0 || qty > list[found].qty) {
            printf("Invalid quantity! Available stock: %d\n", list[found].qty);
            continue;
        }

        // Update stock and add item to bill
        list[found].qty -= qty;
        bill[billCount].qty = qty;
        bill[billCount].price = list[found].price;
        bill[billCount].total = list[found].price * qty;
        sprintf(bill[billCount].name, "%s", list[found].name);

        grandTotal += bill[billCount].total;
        billCount++;
        printf("Added to bill!\n");
    }

    if (billCount == 0) {
        printf("No items purchased. Bill cancelled.\n");
        return;
    }

    // Save updated stock back to products.txt
    fp = fopen("products.txt", "w");
    if (fp != NULL) {
        for (int i = 0; i < count; i++) {
            fprintf(fp, "%d %s %.2f %d\n", list[i].id, list[i].name, list[i].price, list[i].qty);
        }
        fclose(fp);
    }

    // Print and save bill to bills.txt
    FILE *bfp = fopen("bills.txt", "a");
    printf("\n========= SUPERMARKET BILL =========\n");
    printf("Customer: %s\n", customer);
    printf("Item\t\tQty\tPrice\tTotal\n");
    printf("------------------------------------\n");

    if (bfp != NULL) {
        fprintf(bfp, "========= SUPERMARKET BILL =========\n");
        fprintf(bfp, "Customer: %s\n", customer);
        fprintf(bfp, "Item\t\tQty\tPrice\tTotal\n");
        fprintf(bfp, "------------------------------------\n");
    }

    for (int i = 0; i < billCount; i++) {
        printf("%-15s\t%d\t%.2f\t%.2f\n",
               bill[i].name, bill[i].qty, bill[i].price, bill[i].total);
        if (bfp != NULL) {
            fprintf(bfp, "%-15s\t%d\t%.2f\t%.2f\n",
                    bill[i].name, bill[i].qty, bill[i].price, bill[i].total);
        }
    }

    printf("------------------------------------\n");
    printf("Grand Total: %.2f\n", grandTotal);
    printf("====================================\n");

    if (bfp != NULL) {
        fprintf(bfp, "------------------------------------\n");
        fprintf(bfp, "Grand Total: %.2f\n", grandTotal);
        fprintf(bfp, "====================================\n\n");
        fclose(bfp);
        printf("Bill saved to bills.txt!\n");
    }
}

// 4. View all saved bills from bills.txt
void viewBills() {
    FILE *fp = fopen("bills.txt", "r");
    if (fp == NULL) {
        printf("\nNo saved bills found!\n");
        return;
    }

    char line[100];
    printf("\n--- Saved Bills ---\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n=== SUPERMARKET BILLING SYSTEM ===\n");
        printf("1. Add Product\n");
        printf("2. View Products\n");
        printf("3. Create Bill\n");
        printf("4. View Saved Bills\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                viewProducts();
                break;
            case 3:
                createBill();
                break;
            case 4:
                viewBills();
                break;
            case 5:
                printf("Thank you! Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
