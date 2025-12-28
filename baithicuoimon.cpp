#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// ======================================================
// 1. lop Employee
// ======================================================
class Employee {
private:
    int id;
    string name;
    float salary;

public:
    Employee() : id(0), name(""), salary(0.0f) {}

    Employee(int id, string name, float salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
    }

    void input(int id) {
        this->id = id;
        cout << "Nhap ten nhan vien: ";
        // Xoa bo nho dem de tranh troi lenh getline
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        getline(cin, this->name);
        cout << "Nhap luong: ";
        cin >> this->salary;
    }

    void printInfo() {
        cout << "ID: " << id << " - Ten: " << name << " - Luong: " << (long long)salary << endl;
    }

    int getId() { return id; }
    void setSalary(float salary) { this->salary = salary; }
};

// ======================================================
// 2. lop EmployeeManager
// ======================================================
class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;

public:
    EmployeeManager() {
        nextId = 3001; // ID bat dau tu 3001
    }

    void addEmployee() {
        Employee emp;
        emp.input(nextId);
        list.push_back(emp);
        nextId++; 
        cout << "=> Them nhan vien thanh cong!\n";
    }

    void showAll() {
        if (list.empty()) {
            cout << "Danh sach nhan vien dang trong!\n";
            return;
        }
        cout << "\n--- DANH SACH NHAN VIEN ---\n";
        for (size_t i = 0; i < list.size(); i++) {
            list[i].printInfo();
        }
    }

    void updateSalaryById() {
        int searchId;
        cout << "Nhap ID can cap nhat luong: ";
        cin >> searchId;

        for (size_t i = 0; i < list.size(); i++) {
            if (list[i].getId() == searchId) {
                float newSalary;
                cout << "Nhap luong moi: ";
                cin >> newSalary;
                list[i].setSalary(newSalary);
                cout << "=> Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "Loi: Khong tim thay ID " << searchId << endl;
    }

    void deleteById() {
        int searchId;
        cout << "Nhap ID can xoa: ";
        cin >> searchId;

        for (vector<Employee>::iterator it = list.begin(); it != list.end(); ++it) {
            if (it->getId() == searchId) {
                list.erase(it);
                cout << "=> Da xoa nhan vien thanh cong!\n";
                return;
            }
        }
        cout << "Loi: Khong tim thay ID " << searchId << endl;
    }

    void menu() {
        int choice;
        do {
            cout << "\n----- QUAN LY NHAN VIEN -----\n";
            cout << "1. Them nhan vien\n";
            cout << "2. Hien thi danh sach\n";
            cout << "3. Cap nhat luong\n";
            cout << "4. Xoa nhan vien\n";
            cout << "5. Thoat\n";
            cout << "-----------------------------\n";
            cout << "Lua chon cua ban: ";
            
            if (!(cin >> choice)) { 
                cout << "Vui long chi nhap so!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (choice) {
                case 1: addEmployee(); break;
                case 2: showAll(); break;
                case 3: updateSalaryById(); break;
                case 4: deleteById(); break;
                case 5: cout << "Tam biet!\n"; break;
                default: cout << "Lua chon khong hop le!\n";
            }
        } while (choice != 5);
    }
};

int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}
