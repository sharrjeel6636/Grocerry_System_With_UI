# 🛒 Smart Grocery Billing System (C + GTK)

A small grocery billing system built using **C language** with a simple **Graphical User Interface (GUI)** using the **GTK toolkit**.  
This application allows users to manage grocery items, calculate totals, apply discounts, and display bills interactively.

---

## 🚀 Features
- Add and manage grocery items (Bread, Milk, Eggs, Rice, Sugar, Oil, Soap, Shampoo)
- Automatic subtotal, discount, and total calculation
- Bulk purchase discounts (5% for >10 items, 10% for >20 items)
- Optional membership discount (5%)
- Optional delivery surcharge for smaller orders
- End-of-day summary: revenue, discounts, highest bill, most purchased item
- Fully GUI-based using **GTK 3**

---

## 🧠 Technologies Used
- **Language:** C  
- **GUI Toolkit:** GTK+ 3  
- **Compiler:** GCC (via MSYS2 MinGW64)  
- **IDE:** Visual Studio Code / MSYS2 Terminal  

---

## ⚙️ Installation & Build (Windows with MSYS2)

1. Install **MSYS2** → [https://www.msys2.org/](https://www.msys2.org/)  
2. Open **MSYS2 MinGW 64-bit** terminal  
3. Install dependencies:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-x86_64-toolchain mingw-w64-x86_64-gtk3 pkgconf
