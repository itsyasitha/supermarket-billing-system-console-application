# Supermarket Management System

## Features

- **Admin Panel**: Add, edit, and delete products
- **Customer Panel**: Browse products and generate receipts with automatic discount calculation
- **File Storage**: Products saved in text file for persistence

## How to Run

**Compile:**
```bash
g++ supermarket.cpp -o supermarket
```

**Run:**
```bash
./supermarket
```

## Usage

### Admin Login
- Email: `yasitha@email.com`
- Password: `yasitha123`

### Main Menu
1. **Administrator** - Manage products (add/edit/delete)
2. **Customer** - Buy products and generate receipt
3. **Exit** - Close the program

## Example

```
====================================
        SUPERMARKET SYSTEM
====================================
1. Administrator
2. Customer
3. Exit
Select option: 2

Code    Name    Price
------------------------------
101     Apple   2.5
102     Bread   1.8

Enter product code: 101
Enter quantity: 5

========== RECEIPT ==========
TOTAL PAYABLE: 12.5
```

## Technologies

- C++
- File I/O for data storage
