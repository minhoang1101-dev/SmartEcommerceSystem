# Smart Ecommerce System

This is a simple terminal-based ecommerce management program written in C++.

## Main Features

- Login and register customer accounts
- View and search products
- Add products to cart and checkout
- View order history
- Recommend products based on views and purchases
- Admin can add, edit, and delete products
- Admin can view statistics and orders

## Demo Accounts

- Admin: `admin` / `admin123`
- Sample customers: check `data/users.txt`

## Build

Run this command in the project folder:

```powershell
g++ -std=c++17 -Ihehe main.cpp Database.cpp Product.cpp User.cpp Order.cpp ShoppingCart.cpp RecommendationEngine.cpp -o ecommerce_app.exe
```

## Run

```powershell
.\ecommerce_app.exe
```

## Project Structure

```text
main.cpp                         main menu and program flow
Database.cpp                     read/write data from txt files
Product.cpp, User.cpp, Order.cpp main classes
ShoppingCart.cpp                 shopping cart
RecommendationEngine.cpp         product recommendation logic
hehe/*.h                         header files
data/*.txt                       program data
```
