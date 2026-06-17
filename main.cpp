#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "Database.h"
#include "RecommendationEngine.h"
#include "ShoppingCart.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int inputInt(string message) {
    int n;
    cout << message;
    cin >> n;
    if (cin.fail()) {
        clearInput();
        return -1;
    }
    return n;
}

double inputDouble(string message) {
    double n;
    cout << message;
    cin >> n;
    if (cin.fail()) {
        clearInput();
        return -1;
    }
    return n;
}

string toLowerText(string text) {
    for (char& c : text) {
        c = (char)tolower(c);
    }
    return text;
}

string shortName(string text, int maxLength) {
    if ((int)text.length() <= maxLength) {
        return text;
    }
    return text.substr(0, maxLength - 3) + "...";
}

void printTitle() {
    cout << "\n========================================\n";
    cout << "       SMART ECOMMERCE SYSTEM\n";
    cout << "========================================\n";
}

void showProducts(const vector<Product>& products) {
    if (products.empty()) {
        cout << "\nNo products found.\n";
        return;
    }

    cout << "\n";
    cout << left << setw(5) << "ID"
         << setw(28) << "Product name"
         << setw(18) << "Category"
         << right << setw(12) << "Price" << "\n";
    cout << string(63, '-') << "\n";

    for (const Product& p : products) {
        cout << left << setw(5) << p.getId()
             << setw(28) << shortName(p.getName(), 27)
             << setw(18) << shortName(p.getCategory(), 17)
             << right << setw(12) << fixed << setprecision(2) << p.getPrice() << "\n";
    }
}

vector<Product> getAllProducts(Database& db) {
    vector<Product> products;
    for (const auto& item : db.getProducts()) {
        products.push_back(item.second);
    }
    return products;
}

void viewProductDetail(Database& db, ShoppingCart& cart, const string& username) {
    int id = inputInt("Enter product ID: ");
    if (id <= 0) {
        cout << "Invalid ID.\n";
        return;
    }

    const Product* product = db.getProduct(id);
    if (product == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    db.logView(username, id);
    product = db.getProduct(id);

    cout << "\n--- Product details ---\n";
    cout << "ID: " << product->getId() << "\n";
    cout << "Name: " << product->getName() << "\n";
    cout << "Category: " << product->getCategory() << "\n";
    cout << "Price: " << fixed << setprecision(2) << product->getPrice() << "\n";
    cout << "Views: " << product->getViews() << "\n";
    cout << "Sold: " << product->getPurchases() << "\n";

    int choice = inputInt("Add to cart? (1: Yes, 0: No): ");
    if (choice == 1) {
        int quantity = inputInt("Enter quantity: ");
        if (quantity > 0) {
            cart.addProduct(id, quantity);
            cout << "Product added to cart.\n";
        } else {
            cout << "Invalid quantity.\n";
        }
    }
}

void searchProducts(Database& db) {
    clearInput();
    string keyword;
    cout << "Enter keyword: ";
    getline(cin, keyword);

    keyword = toLowerText(keyword);
    vector<Product> result;

    for (const auto& item : db.getProducts()) {
        Product p = item.second;
        string name = toLowerText(p.getName());
        string category = toLowerText(p.getCategory());

        if (name.find(keyword) != string::npos || category.find(keyword) != string::npos) {
            result.push_back(p);
        }
    }

    showProducts(result);
}

void showCart(const ShoppingCart& cart, Database& db) {
    if (cart.isEmpty()) {
        cout << "\nYour cart is empty.\n";
        return;
    }

    double total = 0;
    cout << "\n--- Shopping cart ---\n";
    for (const auto& item : cart.getItems()) {
        const Product* p = db.getProduct(item.first);
        if (p == nullptr) {
            continue;
        }

        int quantity = item.second;
        double money = p->getPrice() * quantity;
        total += money;

        cout << p->getId() << ". " << p->getName()
             << " | Qty: " << quantity
             << " | Subtotal: " << fixed << setprecision(2) << money << "\n";
    }
    cout << "Total: " << fixed << setprecision(2) << total << "\n";
}

void cartMenu(Database& db, ShoppingCart& cart, const string& username) {
    while (true) {
        showCart(cart, db);
        if (cart.isEmpty()) {
            return;
        }

        cout << "\n1. Checkout\n";
        cout << "2. Update quantity\n";
        cout << "3. Remove product\n";
        cout << "0. Back\n";

        int choice = inputInt("Choose: ");
        if (choice == 1) {
            if (db.checkout(username, cart)) {
                cout << "Checkout successful.\n";
            } else {
                cout << "Checkout failed.\n";
            }
        } else if (choice == 2) {
            int id = inputInt("Enter product ID: ");
            int quantity = inputInt("Enter new quantity: ");
            cart.updateQuantity(id, quantity);
            cout << "Cart updated.\n";
        } else if (choice == 3) {
            int id = inputInt("Enter product ID: ");
            cart.removeProduct(id);
            cout << "Product removed from cart.\n";
        } else if (choice == 0) {
            return;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void showOrders(Database& db, const string& username) {
    vector<Order> orders = db.getOrdersByUser(username);
    if (orders.empty()) {
        cout << "\nYou do not have any orders yet.\n";
        return;
    }

    cout << "\n--- Order history ---\n";
    for (const Order& order : orders) {
        cout << "Order #" << order.getOrderId()
             << " | Date: " << order.getTimestamp()
             << " | Total: " << fixed << setprecision(2) << order.getTotalPrice() << "\n";

        for (const OrderItem& item : order.getItems()) {
            cout << "  - " << item.productName << " x" << item.quantity
                 << " | Price: " << fixed << setprecision(2) << item.priceAtPurchase << "\n";
        }
    }
}

void showRecommendations(Database& db, const string& username) {
    vector<pair<Product, double>> list = RecommendationEngine::getRecommendations(username, db, 5);

    cout << "\n--- Product recommendations ---\n";
    if (list.empty()) {
        cout << "No recommendations available yet.\n";
        return;
    }

    for (const auto& item : list) {
        Product p = item.first;
        cout << p.getId() << ". " << p.getName()
             << " | " << p.getCategory()
             << " | Price: " << fixed << setprecision(2) << p.getPrice()
             << " | Score: " << fixed << setprecision(1) << item.second << "\n";
    }
}

void customerMenu(Database& db, const string& username) {
    ShoppingCart cart;

    while (true) {
        cout << "\n--- Customer menu: " << username << " ---\n";
        cout << "1. View product list\n";
        cout << "2. View details / add to cart\n";
        cout << "3. Search products\n";
        cout << "4. Product recommendations\n";
        cout << "5. Shopping cart\n";
        cout << "6. Order history\n";
        cout << "0. Logout\n";

        int choice = inputInt("Choose: ");
        if (choice == 1) {
            showProducts(getAllProducts(db));
        } else if (choice == 2) {
            viewProductDetail(db, cart, username);
        } else if (choice == 3) {
            searchProducts(db);
        } else if (choice == 4) {
            showRecommendations(db, username);
        } else if (choice == 5) {
            cartMenu(db, cart, username);
        } else if (choice == 6) {
            showOrders(db, username);
        } else if (choice == 0) {
            cout << "Logged out.\n";
            return;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void productManager(Database& db) {
    while (true) {
        cout << "\n--- Product management ---\n";
        cout << "1. Add product\n";
        cout << "2. Edit product\n";
        cout << "3. Delete product\n";
        cout << "4. View product list\n";
        cout << "0. Back\n";

        int choice = inputInt("Choose: ");
        if (choice == 1) {
            clearInput();
            string name, category;
            cout << "Product name: ";
            getline(cin, name);
            cout << "Category: ";
            getline(cin, category);
            double price = inputDouble("Price: ");

            if (db.addProduct(name, category, price)) {
                cout << "Product added successfully.\n";
            } else {
                cout << "Failed to add product.\n";
            }
        } else if (choice == 2) {
            int id = inputInt("Enter product ID to edit: ");
            const Product* p = db.getProduct(id);
            if (p == nullptr) {
                cout << "Product not found.\n";
                continue;
            }

            clearInput();
            string name, category;
            cout << "New name (leave blank to keep old value): ";
            getline(cin, name);
            cout << "New category (leave blank to keep old value): ";
            getline(cin, category);
            double price = inputDouble("New price (-1 to keep old value): ");

            if (db.editProduct(id, name, category, price)) {
                cout << "Product updated successfully.\n";
            } else {
                cout << "Failed to update product.\n";
            }
        } else if (choice == 3) {
            int id = inputInt("Enter product ID to delete: ");
            if (db.deleteProduct(id)) {
                cout << "Product deleted successfully.\n";
            } else {
                cout << "Failed to delete product.\n";
            }
        } else if (choice == 4) {
            showProducts(getAllProducts(db));
        } else if (choice == 0) {
            return;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void showStats(Database& db) {
    cout << "\n--- Most viewed products ---\n";
    for (const Product& p : db.getMostViewedProducts(5)) {
        cout << p.getId() << ". " << p.getName() << " | Views: " << p.getViews() << "\n";
    }

    cout << "\n--- Best selling products ---\n";
    for (const Product& p : db.getBestSellingProducts(5)) {
        cout << p.getId() << ". " << p.getName() << " | Sold: " << p.getPurchases() << "\n";
    }

    cout << "\n--- Most active users ---\n";
    for (const auto& user : db.getActiveUsers(5)) {
        cout << user.first << " | Total interactions: " << user.second << "\n";
    }
}

void showAllOrders(Database& db) {
    const vector<Order>& orders = db.getOrders();
    if (orders.empty()) {
        cout << "\nThere are no orders yet.\n";
        return;
    }

    cout << "\n--- All orders ---\n";
    for (const Order& order : orders) {
        cout << "Order #" << order.getOrderId()
             << " | User: " << order.getUsername()
             << " | Date: " << order.getTimestamp()
             << " | Total: " << fixed << setprecision(2) << order.getTotalPrice() << "\n";
    }
}

void adminMenu(Database& db) {
    while (true) {
        cout << "\n--- Admin menu ---\n";
        cout << "1. Product management\n";
        cout << "2. System statistics\n";
        cout << "3. View all orders\n";
        cout << "0. Logout\n";

        int choice = inputInt("Choose: ");
        if (choice == 1) {
            productManager(db);
        } else if (choice == 2) {
            showStats(db);
        } else if (choice == 3) {
            showAllOrders(db);
        } else if (choice == 0) {
            cout << "Admin logged out.\n";
            return;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void login(Database& db) {
    string username, password;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    const User* user = db.authenticateUser(username, password);
    if (user == nullptr) {
        cout << "Wrong username or password.\n";
        return;
    }

    cout << "Login successful. Welcome, " << username << "!\n";
    if (user->getRole() == "admin") {
        adminMenu(db);
    } else {
        customerMenu(db, username);
    }
}

void registerAccount(Database& db) {
    string username, password;
    cout << "Enter new username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    if (db.registerUser(username, password, "customer")) {
        cout << "Register successful.\n";
    } else {
        cout << "Register failed. Username may already exist.\n";
    }
}

int main() {
    Database db("data");
    db.loadAll();

    while (true) {
        printTitle();
        cout << "1. Login\n";
        cout << "2. Register customer account\n";
        cout << "0. Exit\n";

        int choice = inputInt("Choose: ");
        if (choice == 1) {
            login(db);
        } else if (choice == 2) {
            registerAccount(db);
        } else if (choice == 0) {
            cout << "Thank you for using the program.\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
