#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

struct Product {
    int id;
    string name;
    float price;
};

Product p[MAX];
int countProducts = 0;

// Add a new product
void addProduct() {
    if (countProducts >= MAX) {
        cout << "\nProduct limit reached!\n";
        return;
    }

    cout << "\nEnter Product ID: ";
    cin >> p[countProducts].id;

    cout << "Enter Product Name: ";
    getline(cin >> ws, p[countProducts].name);

    cout << "Enter Product Price: ";
    cin >> p[countProducts].price;

    countProducts++;
    cout << "\nProduct added successfully!\n";
}

// Display all products
void displayProducts() {
    if (countProducts == 0) {
        cout << "\nNo products available!\n";
        return;
    }

    cout << "\nID\tProduct Name\t\tPrice\n";
    cout << "---------------------------------------------\n";

    for (int i = 0; i < countProducts; i++) {
        cout << p[i].id << "\t" << p[i].name
             << "\t\t" << p[i].price << '\n';
    }
}

// Swap two products
void swapProducts(Product &a, Product &b) {
    Product temp = a;
    a = b;
    b = temp;
}

// Partition function for Quick Sort
int partitionArray(int low, int high) {
    float pivot = p[high].price;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (p[j].price <= pivot) {
            i++;
            swapProducts(p[i], p[j]);
        }
    }

    swapProducts(p[i + 1], p[high]);
    return i + 1;
}

// Quick Sort by price (low to high)
void quickSort(int low, int high) {
    if (low < high) {
        int pivotIndex = partitionArray(low, high);
        quickSort(low, pivotIndex - 1);
        quickSort(pivotIndex + 1, high);
    }
}

// Insertion Sort by product name
void insertionSort() {
    for (int i = 1; i < countProducts; i++) {
        Product key = p[i];
        int j = i - 1;

        while (j >= 0 && p[j].name > key.name) {
            p[j + 1] = p[j];
            j--;
        }

        p[j + 1] = key;
    }

    cout << "\nProducts sorted alphabetically!\n";
}

// Linear Search by product name
void searchProduct() {
    if (countProducts == 0) {
        cout << "\nNo products available!\n";
        return;
    }

    string searchName;
    cout << "\nEnter product name to search: ";
    getline(cin >> ws, searchName);

    for (int i = 0; i < countProducts; i++) {
        if (p[i].name == searchName) {
            cout << "\nProduct found!\n";
            cout << "ID: " << p[i].id << '\n';
            cout << "Name: " << p[i].name << '\n';
            cout << "Price: " << p[i].price << '\n';
            return;
        }
    }

    cout << "\nProduct not found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== PRODUCT PRICE COMPARISON & SORTING SYSTEM =====\n";
        cout << "1. Add Product\n";
        cout << "2. Display Products\n";
        cout << "3. Sort by Price (Quick Sort)\n";
        cout << "4. Sort by Name (Insertion Sort)\n";
        cout << "5. Search Product\n";
        cout << "6. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                if (countProducts > 0) {
                    quickSort(0, countProducts - 1);
                    cout << "\nProducts sorted by price (low to high)!\n";
                } else {
                    cout << "\nNo products available!\n";
                }
                break;

            case 4:
                if (countProducts > 0) {
                    insertionSort();
                } else {
                    cout << "\nNo products available!\n";
                }
                break;

            case 5:
                searchProduct();
                break;

            case 6:
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
