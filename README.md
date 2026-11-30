# 🛒 E-Commerce Shopping Cart with Stackable Discounts (C++)

A C++ Object-Oriented Programming (OOP) project demonstrating dynamic memory management, operator overloading, and function overloading through a simulated e-commerce shopping cart system.

## ✨ Features

* **Object-Oriented Design**: Clean separation of concerns using `Product` and `Cart` classes.
* **Operator Overloading with Chaining**:
  * `+=` adds a `Product` to the cart and returns `*this` to support chained calls.
  * `-=` removes a `Product` by name, shifts remaining items, and returns `*this`.
* **Dynamic Array Resizing**: Automatically doubles internal array capacity when the cart reaches its limit, copying existing elements and freeing old heap memory without using `std::vector`.
* **Overloaded Stackable Discounts (`applyDiscount`)**:
  1. **Flat Discount**: `applyDiscount(int flatAmount)` — Deducts a fixed currency amount.
  2. **Percentage Discount**: `applyDiscount(double percentage)` — Deducts a percentage from the running total.
  3. **Buy-X-Get-Y Offer**: `applyDiscount(int buyX, int getY, string itemName)` — Calculates free item deductions for qualifying product quantities.
* **Step-by-Step Discount Trail**: Logs every applied discount sequentially and displays the savings breakdown in the final bill.
* **Automatic Memory Cleanup (RAII)**: Uses a custom destructor (`~Cart()`) to print the final receipt and safely deallocate all dynamic heap memory (`delete[]`).

## 🛠️ Concepts Demonstrated

* Classes & Constructors
* Operator Overloading (`+=`, `-=`) & Method Chaining (`*this`)
* Function Overloading (Compile-Time Polymorphism)
* Dynamic Memory Allocation (`new[]` / `delete[]`) & Manual Array Resizing
* Destructors & Memory Leak Prevention

## 🚀 Getting Started

### Prerequisites
* A C++ compiler supporting C++11 or later (e.g., `g++`, `clang++`, or MSVC)

### Compilation & Execution

1. **Clone the repository:**
   ```bash
   git clone https://github.com
   cd your-repo-name
   ```

2. **Compile the program:**
   ```bash
   g++ main.cpp -o cart
   ```

3. **Run the executable:**
   * **Windows:**
     ```bash
     cart.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./cart
     ```

## 📄 Sample Output

```text
Added: Notebook ($50)
Added: Notebook ($50)
[System] Cart capacity doubled to 4.
Added: Notebook ($50)
Added: Gel Pen ($20)
[System] Cart capacity doubled to 8.
Added: Gel Pen ($20)
Added: Backpack ($200)
Removed: Gel Pen

============================================
                 FINAL BILL                 
============================================
 - Notebook : $50
 - Notebook : $50
 - Notebook : $50
 - Gel Pen : $20
 - Backpack : $200
--------------------------------------------
Original Subtotal : $370

--- Discount Trail ---
 Step 1: Buy 2 Get 1 Free on Notebook (-$50) -> New Total: $320
 Step 2: Flat Discount of $30 (-$30) -> New Total: $290
 Step 3: Percentage Discount (10%) (-$29) -> New Total: $261
--------------------------------------------
Total Savings     : $109
Final Payable     : $261
============================================
```

## 📁 Project Structure

```text
├── main.cpp      # Complete C++ source code (Product & Cart classes + driver code)
└── README.md     # Project documentation
```
