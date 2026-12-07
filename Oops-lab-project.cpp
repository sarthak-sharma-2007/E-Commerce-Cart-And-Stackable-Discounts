#include <iostream>
#include <string>

using namespace std;

// 1. Product Class
class Product {
public:
    string name;
    double price;

    Product() : name(""), price(0.0) {}
    Product(string n, double p) : name(n), price(p) {}
};

// 2. Cart Class
class Cart {
private:
    Product* items;          
    int capacity;            
    int count;               
    double currentTotal;     

    string* discountTrail;   
    int trailCount;          
    int trailCapacity;       

    
    void resizeItems() {
        capacity *= 2;
        Product* newItems = new Product[capacity];
        for (int i = 0; i < count; i++) {
            newItems[i] = items[i];
        }
        delete[] items;
        items = newItems;
        cout << "[System] Cart capacity doubled to " << capacity << ".\n";
    }

   
    void logDiscount(const string& description, double discountAmount) {
        if (trailCount == trailCapacity) {
            trailCapacity *= 2;
            string* newTrail = new string[trailCapacity];
            for (int i = 0; i < trailCount; i++) {
                newTrail[i] = discountTrail[i];
            }
            delete[] discountTrail;
            discountTrail = newTrail;
        }
        discountTrail[trailCount++] = description + " (-$" + to_string((int)discountAmount) + ") -> New Total: $" + to_string((int)currentTotal);
    }

    double getOriginalSubtotal() const {
        double sum = 0.0;
        for (int i = 0; i < count; i++) {
            sum += items[i].price;
        }
        return sum;
    }

public:
    // Constructor
    Cart(int initialCap = 2) {
        capacity = initialCap;
        count = 0;
        currentTotal = 0.0;
        items = new Product[capacity];

        trailCapacity = 4;
        trailCount = 0;
        discountTrail = new string[trailCapacity];
    }

    
    Cart& operator+=(const Product& p) {
        if (count == capacity) {
            resizeItems();
        }
        items[count++] = p;
        currentTotal = getOriginalSubtotal();
        cout << "Added: " << p.name << " ($" << p.price << ")\n";
        return *this;
    }

    
    Cart& operator-=(const string& pName) {
        for (int i = 0; i < count; i++) {
            if (items[i].name == pName) {
                cout << "Removed: " << items[i].name << "\n";
                for (int j = i; j < count - 1; j++) {
                    items[j] = items[j + 1];
                }
                count--;
                currentTotal = getOriginalSubtotal();
                trailCount = 0; // Reset trail if cart items change
                break;
            }
        }
        return *this;
    }


    void applyDiscount(int flatAmount) {
        if (flatAmount > 0 && currentTotal >= flatAmount) {
            currentTotal -= flatAmount;
            logDiscount("Flat Discount of $" + to_string(flatAmount), flatAmount);
        }
    }


    void applyDiscount(double percentage) {
        if (percentage > 0.0 && percentage <= 100.0) {
            double discount = currentTotal * (percentage / 100.0);
            currentTotal -= discount;
            logDiscount("Percentage Discount (" + to_string((int)percentage) + "%)", discount);
        }
    }


    void applyDiscount(int buyX, int getY, const string& itemName) {
        int matchingCount = 0;
        double itemPrice = 0.0;

        for (int i = 0; i < count; i++) {
            if (items[i].name == itemName) {
                matchingCount++;
                itemPrice = items[i].price;
            }
        }

        int groupSize = buyX + getY;
        if (matchingCount >= groupSize && itemPrice > 0) {
            int freeItems = (matchingCount / groupSize) * getY;
            double discount = freeItems * itemPrice;
            currentTotal -= discount;
            logDiscount("Buy " + to_string(buyX) + " Get " + to_string(getY) + " Free on " + itemName, discount);
        } else {
            cout << "[Offer Not Applicable] Need at least " << groupSize << " units of '" << itemName << "'.\n";
        }
    }

    void printBill() const {
        double original = getOriginalSubtotal();
        cout << "\n============================================\n";
        cout << "                 FINAL BILL                 \n";
        cout << "============================================\n";
        for (int i = 0; i < count; i++) {
            cout << " - " << items[i].name << " : $" << items[i].price << "\n";
        }
        cout << "--------------------------------------------\n";
        cout << "Original Subtotal : $" << original << "\n";

        cout << "\n--- Discount Trail ---\n";
        if (trailCount == 0) {
            cout << " No discounts applied.\n";
        } else {
            for (int i = 0; i < trailCount; i++) {
                cout << " Step " << (i + 1) << ": " << discountTrail[i] << "\n";
            }
        }
        cout << "--------------------------------------------\n";
        cout << "Total Savings     : $" << (original - currentTotal) << "\n";
        cout << "Final Payable     : $" << currentTotal << "\n";
        cout << "============================================\n";
    }

    ~Cart() {
        printBill();
        delete[] items;
        delete[] discountTrail;
    }
};

int main() {
    Cart myCart(2);

    Product notebook("Notebook", 50.0);
    Product pen("Gel Pen", 20.0);
    Product bag("Backpack", 200.0);


    (((myCart += notebook) += notebook) += notebook) += pen;
    (myCart += pen) += bag;

    myCart -= "Gel Pen";
    myCart.applyDiscount(2, 1, "Notebook"); // 1. Buy 2 Get 1 Free on Notebooks (-$50)
    myCart.applyDiscount(30);               // 2. Flat $30 discount (-$30)
    myCart.applyDiscount(10.0);             // 3. 10% discount on remaining total

    return 0;
}

