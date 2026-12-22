#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct
{
    int code;
    char name[30];
    char category[10];
    double price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

int count = 0;

void showMenu(void);
void showMainMenu(void);
void getItemDetails(int code, Item *item);
void addItem(Item items[], int *count);
void removeItem(Item items[], int *count);
void displayBill(Item items[], int count);
void saveOrder(Item items[], int count);
void loadOrder(Item items[], int *count);
double calculateSubtotal(Item items[], int count);
double calculateDiscount(double subtotal);
double calculateTotal(double subtotal, double discount);
void takePayment(double total);

int main(void)
{
    int choice;

    do
    {
        showMainMenu();

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addItem(items, &count);
                break;

            case 2:
                removeItem(items, &count);
                break;

            case 3:
                displayBill(items, count);
                break;

            case 4:
                saveOrder(items, count);
                break;

            case 5:
                loadOrder(items, &count);
                break;

            case 6:
                if (count > 0)
                {
                    double subtotal;
                    double discount;
                    double total;

                    subtotal = calculateSubtotal(items, count);
                    discount = calculateDiscount(subtotal);
                    total = calculateTotal(subtotal, discount);

                    displayBill(items, count);
                    takePayment(total);
                }
                else
                {
                    printf("\nNo items in the order!\n");
                }
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 6);

    printf("\nThank you for using the canteen billing system!\n");

    return 0;
}

void showMenu(void)
{
    printf("\n============================================\n");
    printf("                FOOD MENU                   \n");
    printf("============================================\n");

    printf("%-6s%-20s%-12s%10s\n",
           "CODE", "ITEM", "CATEGORY", "PRICE");

    printf("--------------------------------------------\n");

    printf("%-6d%-20s%-12s%10.2f\n", 101, "Chicken Meal", "Meal", 180.00);
    printf("%-6d%-20s%-12s%10.2f\n", 102, "Beef Burger", "Meal", 220.00);
    printf("%-6d%-20s%-12s%10.2f\n", 103, "French Fries", "Snack", 80.00);
    printf("%-6d%-20s%-12s%10.2f\n", 104, "Samosa", "Snack", 30.00);
    printf("%-6d%-20s%-12s%10.2f\n", 105, "Soft Drink", "Drink", 40.00);
    printf("%-6d%-20s%-12s%10.2f\n", 106, "Mineral Water", "Drink", 20.00);

    printf("============================================\n");
}

void showMainMenu(void)
{
    printf("\n============================================\n");
    printf("          CANTEEN ORDER AND BILLING         \n");
    printf("============================================\n");

    printf("1. Add Item\n");
    printf("2. Remove Item\n");
    printf("3. View Bill\n");
    printf("4. Save Order\n");
    printf("5. Load Order\n");
    printf("6. Checkout and Exit\n");

    printf("============================================\n");
}

void getItemDetails(int code, Item *item)
{
    switch (code)
    {
        case 101:
            strcpy(item->name, "Chicken Meal");
            strcpy(item->category, "Meal");
            item->price = 180.00;
            break;

        case 102:
            strcpy(item->name, "Beef Burger");
            strcpy(item->category, "Meal");
            item->price = 220.00;
            break;

        case 103:
            strcpy(item->name, "French Fries");
            strcpy(item->category, "Snack");
            item->price = 80.00;
            break;

        case 104:
            strcpy(item->name, "Samosa");
            strcpy(item->category, "Snack");
            item->price = 30.00;
            break;

        case 105:
            strcpy(item->name, "Soft Drink");
            strcpy(item->category, "Drink");
            item->price = 40.00;
            break;

        case 106:
            strcpy(item->name, "Mineral Water");
            strcpy(item->category, "Drink");
            item->price = 20.00;
            break;

        default:
            item->price = 0.0;
    }
}

void addItem(Item items[], int *count)
{
    int code;
    int quantity;
    Item newItem;

    if (*count >= MAX_ITEMS)
    {
        printf("\nOrder list is full!\n");
        return;
    }

    showMenu();

    printf("\nEnter item code: ");
    scanf("%d", &code);

    getItemDetails(code, &newItem);

    if (newItem.price == 0)
    {
        printf("\nInvalid item code!\n");
        return;
    }

    printf("Selected item: %s\n", newItem.name);
    printf("Item price: %.2f Tk\n", newItem.price);

    printf("Enter quantity: ");
    scanf("%d", &quantity);

    if (quantity <= 0)
    {
        printf("\nInvalid quantity!\n");
        return;
    }

    newItem.code = code;
    newItem.quantity = quantity;

    items[*count] = newItem;

    (*count)++;

    printf("\nItem added successfully!\n");
}

void removeItem(Item items[], int *count)
{
    int line;
    int i;

    if (*count == 0)
    {
        printf("\nNo items available to remove!\n");
        return;
    }

    displayBill(items, *count);

    printf("\nEnter line number to remove: ");
    scanf("%d", &line);

    if (line < 1 || line > *count)
    {
        printf("\nInvalid line number!\n");
        return;
    }

    for (i = line - 1; i < *count - 1; i++)
    {
        items[i] = items[i + 1];
    }

    (*count)--;

    printf("\nItem removed successfully!\n");
}

double calculateSubtotal(Item items[], int count)
{
    if (count == 0)
    {
        return 0;
    }

    return items[count - 1].price * items[count - 1].quantity
           + calculateSubtotal(items, count - 1);
}

double calculateDiscount(double subtotal)
{
    return subtotal * 0.15;
}

double calculateTotal(double subtotal, double discount)
{
    return subtotal - discount;
}

void displayBill(Item items[], int count)
{
    int i;
    double subtotal;
    double discount;
    double total;

    if (count == 0)
    {
        printf("\nNo items in the order!\n");
        return;
    }

    printf("\n============================================================\n");
    printf("                     CUSTOMER BILL                         \n");
    printf("============================================================\n");

    printf("%-6s%-20s%8s%8s%12s\n",
           "CODE", "ITEM", "PRICE", "QTY", "TOTAL");

    printf("------------------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-6d%-20s%8.2f%8d%12.2f\n",
               items[i].code,
               items[i].name,
               items[i].price,
               items[i].quantity,
               items[i].price * items[i].quantity);
    }

    subtotal = calculateSubtotal(items, count);
    discount = calculateDiscount(subtotal);
    total = calculateTotal(subtotal, discount);

    printf("------------------------------------------------------------\n");

    printf("Subtotal:              %.2f Tk\n", subtotal);
    printf("Discount (15%%):        %.2f Tk\n", discount);
    printf("Total Bill:             %.2f Tk\n", total);

    printf("============================================================\n");
}

void saveOrder(Item items[], int count)
{
    int i;
    FILE *file;

    file = fopen("canteen_order.txt", "w");

    if (file == NULL)
    {
        printf("\nUnable to save the order!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        fprintf(file, "%d %d\n",
                items[i].code,
                items[i].quantity);
    }

    fclose(file);

    printf("\nOrder saved successfully!\n");
}

void loadOrder(Item items[], int *count)
{
    int code;
    int quantity;
    int loaded = 0;
    Item newItem;

    FILE *file;

    file = fopen("canteen_order.txt", "r");

    if (file == NULL)
    {
        printf("\nNo saved order found!\n");
        return;
    }

    *count = 0;

    while (fscanf(file, "%d %d", &code, &quantity) == 2)
    {
        if (*count >= MAX_ITEMS)
        {
            break;
        }

        getItemDetails(code, &newItem);

        if (newItem.price > 0 && quantity > 0)
        {
            newItem.code = code;
            newItem.quantity = quantity;

            items[*count] = newItem;

            (*count)++;
            loaded++;
        }
    }

    fclose(file);

    printf("\nOrder loaded successfully!\n");
    printf("Total order lines loaded: %d\n", loaded);
}

void takePayment(double total)
{
    double payment;
    double change;

    do
    {
        printf("\nEnter payment amount: ");
        scanf("%lf", &payment);

        if (payment < total)
        {
            printf("Insufficient payment!\n");
            printf("You still owe: %.2f Tk\n", total - payment);
        }

    } while (payment < total);

    change = payment - total;

    printf("\n============================================\n");
    printf("               PAYMENT RECEIPT             \n");
    printf("============================================\n");

    printf("Total Bill:      %.2f Tk\n", total);
    printf("Payment:         %.2f Tk\n", payment);
    printf("Change:          %.2f Tk\n", change);

    printf("--------------------------------------------\n");
    printf("Thank you for ordering!\n");
    printf("Please visit again.\n");
    printf("============================================\n");
}
