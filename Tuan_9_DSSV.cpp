#include <iostream>
#include <string>
#include <cstdio> 

using namespace std;

// Cấu trúc 1: Thông tin Sinh Viên (Data)
typedef struct SinhVien {
    string HoTen;
    string MSSV;
    int NamSinh;
    float DiemGPA;
} SinhVien;

// Cấu trúc 2: Nút (Node) của danh sách liên kết
typedef struct Node {
    SinhVien data; 
    struct Node* next; 
} Node;

// Cấu trúc 3: Danh sách Liên kết (List)
typedef struct List {
    Node* pHead; 
    Node* pTail; 
} List;

// Hàm khởi tạo Sinh Viên và Node (Giữ nguyên)
SinhVien createSinhVien(string hoTen, string mssv, int namSinh, float gpa) {
    SinhVien sv;
    sv.HoTen = hoTen;
    sv.MSSV = mssv;
    sv.NamSinh = namSinh;
    sv.DiemGPA = gpa;
    return sv;
}

Node* createNode(SinhVien sv) {
    Node* newNode = new Node;
    if (newNode == NULL) {
        cout << "Loi cap phat bo nho cho Node!" << endl;
        return NULL;
    }
    newNode->data = sv;
    newNode->next = NULL; 
    return newNode;
}

void swapData(Node* a, Node* b) {
    SinhVien temp = a->data;
    a->data = b->data;
    b->data = temp;
}

// Khai báo danh sách
void InitSLL(List* list) {
    list->pHead = NULL;
    list->pTail = NULL;
    cout << "Danh sach sinh vien da duoc khoi tao thanh cong." << endl;
}

void AddSV(List* list, Node* p) {
    if (list->pHead == NULL) { 
        list->pHead = list->pTail = p;
    } else {
        p->next = list->pHead; 
        list->pHead = p; 
    }
}
// Hàm in thông tin một sinh viên
void PrintSinhVien(SinhVien sv) {

    printf("%-20s %-10s %-10d %.2f\n", 
           sv.HoTen.c_str(), 
           sv.MSSV.c_str(), 
           sv.NamSinh, 
           sv.DiemGPA);
}

// In danh sách
void PrintList(List* list) {
    if (list->pHead == NULL) {
        cout << "\nDanh sach sinh vien hien dang rong." << endl;
        return;
    }

    cout << "\n--- DANH SACH SINH VIEN ---" << endl;
    printf("%-20s %-10s %-10s %s\n", "Ho Ten", "MSSV", "Nam Sinh", "Diem GPA");
    
    for (int i = 0; i < 52; ++i) {
        cout << "-";
    }
    cout << endl;

    Node* node = list->pHead;
    while (node != NULL) {
        PrintSinhVien(node->data);
        node = node->next;
    }
    for (int i = 0; i < 52; ++i) {
        cout << "-";
    }
    cout << endl;
}
// Tính chiều dài của danh sách
int ListLength(List* list) {
    Node* node = list->pHead;
    int count = 0;
    while (node != NULL) {
        count++;
        node = node->next;
    }
    return count;
}

// Tìm số lượng sinh viên có GPA > 3.2 
int CountGPA_Over3_2(List* list) {
    int count = 0;
    Node* node = list->pHead;
    while (node != NULL) {
        if (node->data.DiemGPA > 3.2) {
            count++;
        }
        node = node->next;
    }
    return count;
}

// Sắp xếp danh sách sinh viên theo thứ tự tăng dần của điểm GPA (Bubble Sort)
void SortListByGPA(List* list) {
    Node* current = NULL;
    Node* index = NULL;

    if (list->pHead == NULL) {
        return;
    }

    for (current = list->pHead; current != NULL; current = current->next) {
        for (index = current->next; index != NULL; index = index->next) {
            if (current->data.DiemGPA > index->data.DiemGPA) {
                swapData(current, index);
            }
        }
    }
    cout << "\nDanh sach da duoc sap xep tang dan theo Diem GPA." << endl;
}

// Thêm vào danh sách một sinh viên mới (GPA = 2.4) và bổ sung vào danh sách theo thứ tự đúng 
void InsertSorted(List* list, Node* newNode) {
    if (list->pHead == NULL) {
        list->pHead = list->pTail = newNode;
        return;
    }
    
    if (newNode->data.DiemGPA < list->pHead->data.DiemGPA) {
        newNode->next = list->pHead;
        list->pHead = newNode;
        return;
    }

    Node* current = list->pHead;
    Node* previous = NULL;
    
    while (current != NULL && current->data.DiemGPA <= newNode->data.DiemGPA) {
        previous = current;
        current = current->next;
    }
    
    newNode->next = current;
    previous->next = newNode;

    if (current == NULL) {
        list->pTail = newNode;
    }

    printf("Da them sinh vien co GPA %.2f vao danh sach theo dung thu tu.\n", newNode->data.DiemGPA);
}
int main() {
    List danhSachSV;
    InitSLL(&danhSachSV);

    // Khởi tạo dữ liệu mẫu
    AddSV(&danhSachSV, createNode(createSinhVien("Nguyen A", "202413221", 2006, 3.3)));
    AddSV(&danhSachSV, createNode(createSinhVien("Tran B", "20234356", 2005, 3.10)));
    AddSV(&danhSachSV, createNode(createSinhVien("C", "20223234", 2004, 3.80)));
    AddSV(&danhSachSV, createNode(createSinhVien("Thi D", "20203020", 2002, 2.9)));

    cout << "\n--- DANH SACH BAN DAU ---";
    PrintList(&danhSachSV);

    int length = ListLength(&danhSachSV);
    cout << "\nChieu dai cua danh sach hien tai: " << length << " sinh vien." << endl;

    int count_gpa = CountGPA_Over3_2(&danhSachSV);
    cout << "So luong sinh vien co GPA > 3.2 la: " << count_gpa << " sinh vien." << endl;

    SortListByGPA(&danhSachSV);
    cout << "\n--- DANH SACH SAU KHI SAP XEP ---";
    PrintList(&danhSachSV);

    SinhVien svMoi = createSinhVien("DO RE MI", "202413990", 2006, 2.40);
    InsertSorted(&danhSachSV, createNode(svMoi));

    cout << "\n--- DANH SACH SAU KHI THEM SV MOI ---";
    PrintList(&danhSachSV);
    
    return 0;

}
