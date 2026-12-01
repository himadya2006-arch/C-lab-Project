#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

struct Item {
    int code;
    string name;
    int quantity;
    double price;
    double gst;
};

struct Cart {
    Item items[50];
    int count;
};

double computeAmount(Item item) {
    double amount = item.price * item.quantity;
    return amount + (amount * item.gst / 100);
}

double computeAmount(Cart cart) {
    double total = 0;

    for (int i = 0; i < cart.count; i++) {
        total += computeAmount(cart.items[i]);
    }

    return total;
}

double computeAmount(Cart cart, double discount) {
    double total = 0;

    for (int i = 0; i < cart.count; i++) {
        double amount = cart.items[i].price *
                        cart.items[i].quantity;

        amount -= amount * discount / 100;

        double tax = amount * cart.items[i].gst / 100;

        total += amount + tax;
    }

    return total;
}

void printBill(Cart cart, bool member) {
    double discount = member ? 5 : 0;
    double subtotal = 0;
    double totalGST = 0;

    int slabs[5] = {0, 5, 12, 18, 28};
    double slabTax[5] = {0};

    static int billNo = 1;

    cout << "\n\n========== SUPERMARKET BILL ==========\n";
    cout << "Bill Number: " << billNo++ << endl;

    cout << left << setw(15) << "Item"
         << setw(8) << "Qty"
         << setw(10) << "Price"
         << setw(8) << "GST"
         << setw(12) << "Amount" << endl;

    cout << "-----------------------------------------------\n";

    for (int i = 0; i < cart.count; i++) {
        Item item = cart.items[i];

        double amount = item.price * item.quantity;
        double itemDiscount = amount * discount / 100;
        double taxable = amount - itemDiscount;
        double tax = taxable * item.gst / 100;

        subtotal += amount;
        totalGST += tax;

        for (int j = 0; j < 5; j++) {
            if (item.gst == slabs[j]) {
                slabTax[j] += tax;
            }
        }

        cout << left << setw(15) << item.name
             << setw(8) << item.quantity
             << setw(10) << fixed << setprecision(2)
             << item.price
             << setw(8) << item.gst
             << setw(12) << taxable + tax << endl;
    }

    double discountAmount = subtotal * discount / 100;

    double finalAmount;

    if (member) {
        finalAmount = computeAmount(cart, discount);
    } else {
        finalAmount = computeAmount(cart);
    }

    cout << "\n----------- GST SUMMARY -----------\n";

    for (int i = 0; i < 5; i++) {
        if (slabTax[i] > 0) {
            cout << slabs[i] << "% GST: Rs. "
                 << slabTax[i] << endl;
        }
    }

    cout << "\nSubtotal      : Rs. " << subtotal;
    cout << "\nDiscount      : Rs. " << discountAmount;
    cout << "\nTotal GST     : Rs. " << totalGST;
    cout << "\nFinal Amount  : Rs. " << finalAmount;

    cout << "\n====================================\n";
    cout << "       THANK YOU! VISIT AGAIN\n";
    cout << "====================================\n";

    ofstream file("sales_today.txt", ios::app);

    if (file.is_open()) {
        file << fixed << setprecision(2);

        file << "Bill No: " << billNo - 1
             << " | Subtotal: " << subtotal
             << " | Discount: " << discountAmount
             << " | GST: " << totalGST
             << " | Total: " << finalAmount << endl;

        file.close();

        cout << "\nBill saved successfully!\n";
    } else {
        cout << "\nFile opening error!\n";
    }
}

int main() {
    char again;

    do {
        Cart cart;
        cart.count = 0;

        int n;
        char choice;

        cout << "\n====================================\n";
        cout << "     SUPERMARKET BILLING SYSTEM\n";
        cout << "====================================\n";

        cout << "\nEnter number of items: ";
        cin >> n;

        if (n < 1 || n > 50) {
            cout << "Invalid number of items!\n";
            continue;
        }

        for (int i = 0; i < n; i++) {
            cout << "\nEnter Item " << i + 1 << " Details\n";

            cout << "Item Code: ";
            cin >> cart.items[i].code;

            cout << "Item Name: ";
            cin >> ws;
            getline(cin, cart.items[i].name);

            cout << "Quantity: ";
            cin >> cart.items[i].quantity;

            cout << "Price: ";
            cin >> cart.items[i].price;

            cout << "GST (0, 5, 12, 18, 28): ";
            cin >> cart.items[i].gst;

            if (cart.items[i].quantity <= 0 ||
                cart.items[i].price < 0 ||
                (cart.items[i].gst != 0 &&
                 cart.items[i].gst != 5 &&
                 cart.items[i].gst != 12 &&
                 cart.items[i].gst != 18 &&
                 cart.items[i].gst != 28)) {

                cout << "Invalid item details!\n";
                cart.count = 0;
                break;
            }

            cart.count++;
        }

        if (cart.count != n) {
            continue;
        }

        cout << "\nMembership Customer? (y/n): ";
        cin >> choice;

        bool member = (choice == 'y' || choice == 'Y');

        if (member) {
            cout << "\n5% Membership Discount Applied!\n";
        }

        printBill(cart, member);

        cout << "\nGenerate another bill? (y/n): ";
        cin >> again;

    } while (again == 'y' || again == 'Y');

    cout << "\nThank you for using the system!\n";

    return 0;
}
