# 🏥 Hospital Management System

## 📌 Project Overview
The Hospital Management System is a C++ console-based application designed to manage daily hospital operations. It provides an organized way to handle patients, doctors, appointments, medicines, room allocation, and billing.

## ✨ Features

- **Admin Login:** Authentication system for secure access.
- **Patient Management:** Register, view, and search patients.
- **Doctor Management:** Add and view doctors with their specializations and fees.
- **Appointment Management:** Book, view, and cancel appointments.
- **Medical Records:** Update patient diagnosis and prescriptions.
- **Pharmacy Management:** Add medicines, manage stock, and sell medicines.
- **Room Management:** View, allocate, and discharge hospital rooms.
- **Billing System:** Generate bills and manage payments.
- **Hospital Reports:** View hospital statistics and outstanding bills.
- **File Handling:** Automatically save and load records using text files.

## 🛠️ Technologies Used

- C++
- Object-Oriented Programming (OOP)
- File Handling (`ifstream`, `ofstream`)
- Standard Template Library headers
- Visual Studio

## 📚 OOP Concepts Implemented

| Concept | Implementation |
|---|---|
| Classes & Objects | Patient, Doctor, Medicine, Hospital |
| Inheritance | Patient and Doctor inherit from Person |
| Encapsulation | Private data members in Hospital |
| Abstraction | Abstract Person class |
| Polymorphism | Virtual display() function |
| Constructors | Object initialization |
| Friend Class | Hospital accesses Patient and Doctor members |

## 💾 Data Storage

The project uses text files to store information permanently:

- `patients.txt`
- `doctors.txt`
- `medicines.txt`
- `appointments.txt`
- `rooms.txt`

## 🚀 How to Run

1. Download or clone this repository.
2. Open Visual Studio.
3. Create a C++ Console Application.
4. Add the `main.cpp` source file.
5. Build and run the project.
6. Log in using the demonstration credentials.

## 🔐 Default Login

- Username: `Hannan`
- Password: `1234`

## 🔮 Future Improvements

- MySQL database integration.
- Multiple user roles.
- Password encryption.
- Medicine expiry notifications.
- Detailed payment history.
- Graphical User Interface (GUI).

## 🎯 Project Objective

The main objective is to demonstrate the practical implementation of C++ and Object-Oriented Programming concepts in a real-world hospital management scenario.

## 👨‍💻 Project Type

Academic Project | C++ | Object-Oriented Programming | Hospital Management

---

**Developed as an academic C++ OOP project.**
