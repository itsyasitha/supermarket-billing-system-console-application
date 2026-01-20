#include <iostream>
#include <fstream>
#include <cstdlib>   // exit()
using namespace std;

/*
    Supermarket Management System
    Terminal-based C++ Project
*/

class Shopping
{
private:
    int pcode;
    float price;
    float discount;
    string pname;

public:
    void menu();
    void administrator();
    void buyer();

    void addProduct();
    void editProduct();
    void deleteProduct();

    void listProducts();
    void generateReceipt();
};

// ===================== MAIN MENU =====================
void Shopping::menu()
{
    int choice;
    string email, password;

    while (true)
    {
        cout << "\n====================================\n";
        cout << "        SUPERMARKET SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Administrator\n";
        cout << "2. Customer\n";
        cout << "3. Exit\n";
        cout << "Select option: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "\n--- Administrator Login ---\n";
            cout << "Email: ";
            cin >> email;
            cout << "Password: ";
            cin >> password;

            if (email == "yasitha@email.com" && password == "yasitha123")
                administrator();
            else
                cout << "Invalid credentials!\n";
            break;

        case 2:
            buyer();
            break;

        case 3:
            cout << "Exiting program...\n";
            exit(0);

        default:
            cout << "Invalid choice!\n";
        }
    }
}

// ===================== ADMIN MENU =====================
void Shopping::administrator()
{
    int choice;

    while (true)
    {
        cout << "\n========== ADMIN MENU ==========\n";
        cout << "1. Add Product\n";
        cout << "2. Edit Product\n";
        cout << "3. Delete Product\n";
        cout << "4. Back to Main Menu\n";
        cout << "Select option: ";
        cin >> choice;

        switch (choice)
        {
        case 1: addProduct(); break;
        case 2: editProduct(); break;
        case 3: deleteProduct(); break;
        case 4: return;
        default: cout << "Invalid option!\n";
        }
    }
}

// ===================== BUYER MENU =====================
void Shopping::buyer()
{
    int choice;

    while (true)
    {
        cout << "\n========== BUYER MENU ==========\n";
        cout << "1. Buy Products\n";
        cout << "2. Back\n";
        cout << "Select option: ";
        cin >> choice;

        switch (choice)
        {
        case 1: generateReceipt(); break;
        case 2: return;
        default: cout << "Invalid option!\n";
        }
    }
}

// ===================== ADD PRODUCT =====================
void Shopping::addProduct()
{
    fstream file;
    int code;
    float p, d;
    string name;
    bool exists = false;

    cout << "\nEnter product code: ";
    cin >> pcode;
    cout << "Enter product name: ";
    cin >> pname;
    cout << "Enter price: ";
    cin >> price;
    cout << "Enter discount (%): ";
    cin >> discount;

    file.open("database.txt", ios::in);
    if (file)
    {
        while (file >> code >> name >> p >> d)
        {
            if (code == pcode)
            {
                exists = true;
                break;
            }
        }
        file.close();
    }

    if (exists)
    {
        cout << "Product code already exists!\n";
        return;
    }

    file.open("database.txt", ios::app);
    file << pcode << " " << pname << " " << price << " " << discount << endl;
    file.close();

    cout << "Product added successfully!\n";
}

// ===================== EDIT PRODUCT =====================
void Shopping::editProduct()
{
    fstream file, temp;
    int key;
    bool found = false;

    listProducts();
    cout << "\nEnter product code to edit: ";
    cin >> key;

    file.open("database.txt", ios::in);
    temp.open("temp.txt", ios::out);

    while (file >> pcode >> pname >> price >> discount)
    {
        if (pcode == key)
        {
            cout << "New product code: ";
            cin >> pcode;
            cout << "New name: ";
            cin >> pname;
            cout << "New price: ";
            cin >> price;
            cout << "New discount: ";
            cin >> discount;
            found = true;
        }
        temp << pcode << " " << pname << " " << price << " " << discount << endl;
    }

    file.close();
    temp.close();

    remove("database.txt");
    rename("temp.txt", "database.txt");

    if (found)
        cout << "Product updated successfully!\n";
    else
        cout << "Product not found!\n";
}

// ===================== DELETE PRODUCT =====================
void Shopping::deleteProduct()
{
    fstream file, temp;
    int key;
    bool found = false;

    listProducts();
    cout << "\nEnter product code to delete: ";
    cin >> key;

    file.open("database.txt", ios::in);
    temp.open("temp.txt", ios::out);

    while (file >> pcode >> pname >> price >> discount)
    {
        if (pcode == key)
        {
            found = true;
            continue;
        }
        temp << pcode << " " << pname << " " << price << " " << discount << endl;
    }

    file.close();
    temp.close();

    remove("database.txt");
    rename("temp.txt", "database.txt");

    if (found)
        cout << "Product deleted successfully!\n";
    else
        cout << "Product not found!\n";
}

// ===================== LIST PRODUCTS =====================
void Shopping::listProducts()
{
    fstream file("database.txt", ios::in);

    if (!file)
    {
        cout << "No products available.\n";
        return;
    }

    cout << "\nCode\tName\tPrice\n";
    cout << "------------------------------\n";
    while (file >> pcode >> pname >> price >> discount)
        cout << pcode << "\t" << pname << "\t" << price << endl;

    file.close();
}

// ===================== RECEIPT =====================
void Shopping::generateReceipt()
{
    fstream file;
    int codes[100], qty[100], count = 0;
    char choice;
    float total = 0;

    listProducts();

    do
    {
        cout << "\nEnter product code: ";
        cin >> codes[count];
        cout << "Enter quantity: ";
        cin >> qty[count];
        count++;

        cout << "Add another product? (y/n): ";
        cin >> choice;
    } while (choice == 'y');

    cout << "\n========== RECEIPT ==========\n";
    cout << "Code\tName\tQty\tFinal Price\n";

    for (int i = 0; i < count; i++)
    {
        file.open("database.txt", ios::in);
        while (file >> pcode >> pname >> price >> discount)
        {
            if (pcode == codes[i])
            {
                float amount = price * qty[i];
                float finalAmount = amount - (amount * discount / 100);
                total += finalAmount;

                cout << pcode << "\t" << pname << "\t"
                     << qty[i] << "\t" << finalAmount << endl;
            }
        }
        file.close();
    }

    cout << "------------------------------\n";
    cout << "TOTAL PAYABLE: " << total << endl;
}

// ===================== MAIN =====================
int main()
{
    Shopping system;
    system.menu();
    return 0;
}
