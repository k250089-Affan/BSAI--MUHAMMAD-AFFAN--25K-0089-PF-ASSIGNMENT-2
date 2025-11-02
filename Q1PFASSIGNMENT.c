#include <stdio.h>
#define MAX_BOOKS 100

int findBookIndex(int isbns[], int count, int isbn)
{
    int i;
    for(i=0;i<count;i++)
    {
        if(isbns[i]==isbn)
        {
            return i;
        }
    }
    return -1;
}

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count)
{
    if(*count>=MAX_BOOKS)
    {
        printf("Inventory full! Cannot add more books.\n");
        return;
    }

    int isbn;
    printf("Enter ISBN: ");
    scanf("%d",&isbn);

    if(findBookIndex(isbns,*count,isbn)!=-1)
    {
        printf("Book with this ISBN already exists!\n");
        return;
    }

    isbns[*count]=isbn;
    printf("Enter Book Title (only letters and spaces): ");
    getchar();
    scanf("%[A-Za-z ]",titles[*count]);

    printf("Enter Price: ");
    scanf("%f",&prices[*count]);

    printf("Enter Quantity: ");
    scanf("%d",&quantities[*count]);

    (*count)++;
    printf("Book added successfully!\n");
}

void processSale(int isbns[], int quantities[], int count)
{
    if(count==0)
    {
        printf("No books available.\n");
        return;
    }

    int isbn, sold;
    printf("Enter ISBN: ");
    scanf("%d",&isbn);

    int index=findBookIndex(isbns,count,isbn);
    if(index==-1)
    {
        printf("Book not found!\n");
        return;
    }

    printf("Enter quantity sold: ");
    scanf("%d",&sold);

    if(sold>quantities[index])
    {
        printf("Not enough stock! Only %d left.\n",quantities[index]);
    }
    else
    {
        quantities[index]-=sold;
        printf("Sale processed. Remaining: %d\n",quantities[index]);
    }
}

void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count)
{
    int i, found=0;
    printf("\nBooks with less than 5 copies:\n");
    for(i=0;i<count;i++)
    {
        if(quantities[i]<5)
        {
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantity: %d\n",
            isbns[i],titles[i],prices[i],quantities[i]);
            found=1;
        }
    }

    if(found==0)
    {
        printf("All books have enough stock.\n");
    }
}

int main()
{
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int count=0,choice;

    do
    {
        printf("\n--- Liberty Books Inventory ---\n");
        printf("1. Add New Book\n");
        printf("2. Process Sale\n");
        printf("3. Low Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);

        if(choice==1)
        {
            addBook(isbns,titles,prices,quantities,&count);
        }
        else if(choice==2)
        {
            processSale(isbns,quantities,count);
        }
        else if(choice==3)
        {
            lowStockReport(isbns,titles,prices,quantities,count);
        }
        else if(choice==4)
        {
            printf("Exiting...\n");
        }
        else
        {
            printf("Invalid choice! Try again.\n");
        }

    }while(choice!=4);

    return 0;
}
