# Supermarket Billing System (C++)

## Project Description
The Supermarket Billing System is a C++ console-based application that helps generate customer bills automatically. It calculates item prices, quantities, GST, membership discounts, and the final payable amount.

It also saves the generated bill details in a text file for future reference.

## Features
- Enter multiple product details.
- Calculate item-wise amounts.
- Calculate GST (0%, 5%, 12%, 18%, 28%).
- Apply a 5% membership discount.
- Generate a detailed supermarket bill.
- Display GST summary according to tax slabs.
- Automatically generate bill numbers.
- Save sales records in `sales_today.txt`.
- Generate multiple bills in one execution.

## Technologies Used
- Programming Language: C++
- Compiler: GCC / MinGW
- IDE: Visual Studio Code
- Header Files:
  - `iostream`
  - `string`
  - `fstream`
  - `iomanip`

## Concepts Used
1. Structures (`struct Item`, `struct Cart`)
2. Functions
3. Function Overloading
4. Arrays
5. Loops (`for`, `do-while`)
6. Conditional Statements (`if-else`)
7. Static Variables
8. File Handling
9. GST and Discount Calculations
10. Input and Output Operations

## How to Run the Project

### Step 1: Clone the Repository
```bash
git clone YOUR_GITHUB_REPOSITORY_LINK
```

### Step 2: Open the Project
Open the project folder in Visual Studio Code.

### Step 3: Compile the Program
```bash
g++ main.cpp -o supermarket
```

### Step 4: Run the Program
```bash
./supermarket
```

For Windows:
```bash
supermarket.exe
```

## Sample Input
```text
Enter number of items: 2

Item Code: 101
Item Name: Rice
Quantity: 2
Price: 50
GST: 5

Item Code: 102
Item Name: Soap
Quantity: 3
Price: 30
GST: 18

Membership Customer? (y/n): y
```

## Output
The program displays:
- Item name
- Quantity
- Price
- GST percentage
- Item-wise amount
- GST summary
- Subtotal
- Membership discount
- Total GST
- Final payable amount

## File Handling
The program stores sales records in a file named:

`sales_today.txt`

It saves:
- Bill Number
- Subtotal
- Discount
- GST
- Final Total

## Future Improvements
- Add product search using item codes.
- Add inventory management.
- Add customer details.
- Add a graphical user interface (GUI).
- Generate printable PDF bills.

## Conclusion
The Supermarket Billing System is a simple C++ project that demonstrates the practical use of programming concepts. It makes billing easier by automating price calculations, GST calculations, discounts, and sales record management.

---
**Project:** Supermarket Billing System  
**Language:** C++  
**Project Type:** Console-Based Application
