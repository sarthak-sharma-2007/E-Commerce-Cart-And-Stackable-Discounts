#include <iostream>
#include <string>

using namespace std;

// 1. Product Class
class Product {
public:
    string name;
    double price;

    Product() {} // Default constructor needed for dynamic array
    Product(string n, double p) {
        name = n;
        price = p;
    }
};

// Bill Class
class Bill {
public:
    void print(Product* items, int count, double finalTotal) {
        cout << "\n--- FINAL BILL ---\n";
        for (int i = 0; i < count; i++) {
            cout << items[i].name << " : $" << items[i].price << endl;
        }
        cout << "------------------\n";
        cout << "Total Payable: $" << finalTotal << endl;
    }
};

// 1. Cart Class
class Cart {
private:
    Product* items;
    int capacity;
    int count;
    double total;

    // 4. Resize dynamic array when full
    void resize() {
        capacity *= 2;
        Product* newItems = new Product[capacity];
        for (int i = 0; i < count; i++) {
            newItems[i] = items[i];
        }
        delete[] items;
        items = newItems;
        cout << "[Cart Resized to " << capacity << "]\n";
    }

public:
    Cart(int cap = 2) {
        capacity = cap;
        count = 0;
        total = 0;
        items = new Product[capacity];
    }

    // 2. Overload '+=' to add product (with chaining)
    Cart& operator+=(Product p) {
        if (count == capacity) {
            resize();
        }
        items[count++] = p;
        total += p.price;
        return *this;
    }

    // 2. Overload '-=' to remove product by name (with chaining)
    Cart& operator-=(string name) {
        for (int i = 0; i < count; i++) {
            if (items[i].name == name) {
                total -= items[i].price;
                // Shift remaining items left
                for (int j = i; j < count - 1; j++) {
                    items[j] = items[j + 1];
                }
                count--;
                break;
            }
        }
        return *this;
    }

    // 3. Overload applyDiscount() in 3 ways
    void applyDiscount(int flatAmount) {        // Way 1: Flat cash off
        total -= flatAmount;
    }

    void applyDiscount(double percentage) {     // Way 2: Percentage off
        total -= total * (percentage / 100.0);
    }

    void applyDiscount(string couponCode) {     // Way 3: Promo code
        if (couponCode == "SAVE10") {
            total -= 10;
        }
    }

    // 5. Destructor: Print bill and free memory
    ~Cart() {
        Bill b;
        b.print(items, count, total);
        delete[] items;
    }
};

int main() {
    Cart myCart(2); // Starts with capacity 2

    Product p1("Keyboard", 100);
    Product p2("Mouse", 50);
    Product p3("Headset", 80);

    // Chaining += and -= (Triggers resize when 3rd item is added)
    ((myCart += p1) += p2) += p3;
    myCart -= "Mouse";

    // Applying stackable discounts in sequence
    myCart.applyDiscount(20);         // Flat $20 off
    myCart.applyDiscount(10.0);       // 10% off
    myCart.applyDiscount("SAVE10");   // $10 coupon off

    return 0; // Destructor runs automatically here
}
