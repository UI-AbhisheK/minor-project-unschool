#include <stdio.h>
#include <string.h>

#define MAX_ITEMS   20
#define MAX_ORDERS  100

// Structure for a menu item
typedef struct {
    int code;
    char name[30];
    float price;
} MenuItem;

// Structure for an order
typedef struct {
    int orderNo;
    char customer[30];
    int itemCode;
    int quantity;
    float total;
    int served;   // 0 = waiting, 1 = served
} Order;

MenuItem menu[MAX_ITEMS];
int menuCount = 0;

Order orders[MAX_ORDERS];
int orderCount = 0;
int nextOrderNo = 10000;

// Function prototypes
void initMenu();
void showMenu();
void takeOrder();
void serveOrder();
void displayRecords();

int main() {
    int choice;

    initMenu();

    while (1) {
        printf("\nWelcome To Cafe Aroma\n");
        printf("1. Order\n");
        printf("2. Serve\n");
        printf("3. Display\n");
        printf("4. Exit the program\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: takeOrder(); break;
            case 2: serveOrder(); break;
            case 3: displayRecords(); break;
            case 4: 
                printf("Thanks for visiting Cafe Aroma!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}

// Hard-coded menu (simplified)
void initMenu() {
    menu[0] = (MenuItem){11, "Burger",        130};
    menu[1] = (MenuItem){12, "Chicken Pizza", 180};
    menu[2] = (MenuItem){13, "Fried Chicken", 120};
    menu[3] = (MenuItem){14, "Grilled Chicken", 150};
    menu[4] = (MenuItem){17, "Oreo Shake",    188};
    menu[5] = (MenuItem){18, "Cold Coffee",    65};
    menu[6] = (MenuItem){19, "Cappuccino",     70};
    menu[7] = (MenuItem){20, "Coke",           30};
    menuCount = 8;
}

void showMenu() {
    int i;
    printf("\nMENU\n");
    printf("Code\tItem\t\tPrice\n");
    for (i = 0; i < menuCount; i++) {
        printf("%d\t%-15s%.2f\n", menu[i].code, menu[i].name, menu[i].price);
    }
}

MenuItem* findItemByCode(int code) {
    int i;
    for (i = 0; i < menuCount; i++) {
        if (menu[i].code == code) return &menu[i];
    }
    return NULL;
}

void takeOrder() {
    char name[30];
    int n, i;

    getchar(); // clear newline
    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("How many items you want to order? ");
    scanf("%d", &n);

    float grandTotal = 0.0f;

    for (i = 0; i < n; i++) {
        int code, qty;
        MenuItem *item;

        showMenu();
        printf("Enter chosen item code: ");
        scanf("%d", &code);

        item = findItemByCode(code);
        if (item == NULL) {
            printf("Invalid code, skipping this item.\n");
            continue;
        }

        printf("Please enter the quantity: ");
        scanf("%d", &qty);

        if (orderCount < MAX_ORDERS) {
            orders[orderCount].orderNo = nextOrderNo;
            strcpy(orders[orderCount].customer, name);
            orders[orderCount].itemCode = code;
            orders[orderCount].quantity = qty;
            orders[orderCount].total = item->price * qty;
            orders[orderCount].served = 0;
            grandTotal += orders[orderCount].total;
            orderCount++;
        } else {
            printf("Order limit reached.\n");
        }
    }

    if (grandTotal > 0) {
        printf("Thank you %s for your order. Your bill is %.2f rs.\n",
               name, grandTotal);
        printf("Please wait while we prepare the food.\n");
        nextOrderNo++;   // next order number for future orders
    }
}

void serveOrder() {
    int i;
    for (i = 0; i < orderCount; i++) {
        if (orders[i].served == 0) {
            orders[i].served = 1;
            printf("Order no. %d by %s is ready.\n",
                   orders[i].orderNo, orders[i].customer);
            printf("Enjoy your meal.\n");
            return;
        }
    }
    printf("No pending orders to serve.\n");
}

void displayRecords() {
    int totalTaken = orderCount;
    int totalServed = 0;
    int waiting = 0;
    int i;

    for (i = 0; i < orderCount; i++) {
        if (orders[i].served) totalServed++;
    }
    waiting = totalTaken - totalServed;

    printf("Total order taken: %d\n", totalTaken);
    printf("Total number of order served: %d\n", totalServed);
    printf("Number currently waiting to be served: %d\n", waiting);

    // Show which order is currently being prepared (first waiting)
    for (i = 0; i < orderCount; i++) {
        if (!orders[i].served) {
            printf("Currently preparing food for order no. %d\n",
                   orders[i].orderNo);
            return;
        }
    }
}
