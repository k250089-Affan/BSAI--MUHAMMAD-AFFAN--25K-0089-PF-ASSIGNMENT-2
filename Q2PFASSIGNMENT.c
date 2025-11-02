#include <stdio.h>

int codes[5] = {101, 102, 103, 104, 105};
int stock[5] = {20, 15, 10, 8, 12};
int price[5] = {100, 150, 200, 250, 300};

int cartCodes[20];
int cartQty[20];
int cartCount = 0;

char name[50];
long  cnic;

void customerInfo()
{
    printf("Enter customer name: ");
    scanf("%s", name);
    printf("Enter CNIC number: ");
    scanf("%lld", &cnic);
}

void displayInventory()
{
    printf("\nProduct Code\tStock\tPrice\n");
    for (int i = 0; i < 5; i++)
    {
        printf("%d\t\t%d\t%d\n", codes[i], stock[i], price[i]);
    }
}

void addToCart()
{
    int code, qty, found = 0;
    printf("\nEnter product code: ");
    scanf("%d", &code);
    printf("Enter quantity: ");
    scanf("%d", &qty);

    for (int i = 0; i < 5; i++)
    {
        if (codes[i] == code)
        {
            found = 1;
            if (stock[i] >= qty)
            {
                stock[i] -= qty;
                cartCodes[cartCount] = code;
                cartQty[cartCount] = qty;
                cartCount++;
                printf("Item added to cart.\n");
            }
            else
            {
                printf("Not enough stock available.\n");
            }
        }
    }
    if (!found)
    {
        printf("Invalid product code.\n");
    }
}

float calculateBill()
{
    float total = 0;
    for (int i = 0; i < cartCount; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (cartCodes[i] == codes[j])
            {
                total += price[j] * cartQty[i];
            }
        }
    }
    return total;
}

void showInvoice(float total, float finalTotal, int discountApplied)
{
    printf("\n------ INVOICE ------\n");
    printf("Customer Name: %s\n", name);
    printf("CNIC: %lld\n", cnic);
    printf("Total (without discount): %.2f\n", total);
    if (discountApplied)
        printf("Promo Code 'Eid2025' Applied (25%% OFF)\n");
    printf("Final Bill: %.2f\n", finalTotal);
    printf("---------------------\n");
}

int main()
{
    int choice;
    char ans;

    printf("----- SUPERMARKET MENU -----\n");

    while (1)
    {
        printf("\n1. Enter Customer Info");
        printf("\n2. Display Inventory");
        printf("\n3. Add Item to Cart");
        printf("\n4. Display Total Bill");
        printf("\n5. Show Invoice");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            customerInfo();
        }
        else if (choice == 2)
        {
            displayInventory();
        }
        else if (choice == 3)
        {
            addToCart();
        }
        else if (choice == 4)
        {
            float total = calculateBill();
            printf("\nDo you have promo code Eid2025? (Y/N): ");
            scanf(" %c", &ans);
            float finalTotal = total;
            if (ans == 'Y' || ans == 'y')
            {
                finalTotal = total * 0.75;
                printf("25%% discount applied.\n");
            }
            printf("\nTotal Bill (without discount): %.2f", total);
            printf("\nFinal Bill: %.2f\n", finalTotal);
        }
        else if (choice == 5)
        {
            float total = calculateBill();
            float finalTotal = total;
            int discountApplied = 0;
            printf("\nDo you have promo code Eid2025? (Y/N): ");
            scanf(" %c", &ans);
            if (ans == 'Y' || ans == 'y')
            {
                finalTotal = total * 0.75;
                discountApplied = 1;
            }
            showInvoice(total, finalTotal, discountApplied);
        }
        else if (choice == 6)
        {
            printf("\nExiting system... Goodbye.\n");
            break;
        }
        else
        {
            printf("\nInvalid choice. Try again.\n");
        }
    }

    return 0;
}
