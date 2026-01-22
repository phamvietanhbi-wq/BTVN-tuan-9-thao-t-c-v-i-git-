#include <bits/stdc++.h>
using namespace std;

struct SinhVien {
    string hovaTen;
    string mssv;
    int namSinh;
    float gpa;
};

struct Node {
    SinhVien data;
    Node* next;
};
struct List {
    Node* firstNode;
};
void List_Init(List* list) {
    list->firstNode = NULL;
}
Node* CreateNode(SinhVien sv) {
    Node* newnode = new Node;
    newnode->data = sv;
    newnode->next = NULL;
    return newnode;
}
void List_Add(List* list, SinhVien sv) {
    Node* newnode = CreateNode(sv);
    newnode->next = list->firstNode;
    list->firstNode = newnode;
}
void List_Display(List* list) 
{
    Node* node = list->firstNode;
    if (node == NULL) 
    {
        cout << "Danh sach rong" << "\n";
        return;
    }
    cout << "\n DANH SACH SINH VIEN " << "\n";
    cout << left << setw(20) << "Ho Ten" 
         << setw(15) << "MSSV" 
         << setw(10) << "Nam Sinh" 
         << setw(10) << "GPA" << "\n";
         
    while (node != NULL) {
        cout << left << setw(20) << node->data.hovaTen 
             << setw(15) << node->data.mssv 
             << setw(10) << node->data.namSinh 
             << setw(10) << node->data.gpa << "\n";
        node = node->next;
    }
    cout << "\n";
}

int List_Length(List* list) 
{
    Node* node = list->firstNode;
    int count = 0;
    while (node != NULL) 
    {
        count++;
        node = node->next;
    }
    return count;
}

int Count_HighGPA(List* list) {
    Node* node = list->firstNode;
    int count = 0;
    while (node != NULL) 
    {
        if (node->data.gpa > 3.2) 
        {
            count++;
        }
        node = node->next;
    }
    return count;
}


void List_Sort_GPA_Asc(List* list) 
{
    if (list->firstNode == NULL) return;

    for (Node* i = list->firstNode; i->next != NULL; i = i->next) 
    {
        for (Node* j = i->next; j != NULL; j = j->next) 
        {
            if (i->data.gpa > j->data.gpa) 
            {
                SinhVien temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }
}

void List_Insert_Sorted(List* list, SinhVien sv) {
    Node* newnode = CreateNode(sv);
    if (list->firstNode == NULL || list->firstNode->data.gpa >= sv.gpa) {
        newnode->next = list->firstNode;
        list->firstNode = newnode;
        return;
    }
    Node* current = list->firstNode;
    while (current->next != NULL && current->next->data.gpa < sv.gpa) {
        current = current->next;
    }
    newnode->next = current->next;
    current->next = newnode;
}

int main() {
    List dsSinhVien;
    List_Init(&dsSinhVien);
    List_Add(&dsSinhVien, {"Pham Viet Anh", "202413964", 2006, 3.5});
    List_Add(&dsSinhVien, {"Nguyen Van A",  "202414424", 2006, 3.1});
    List_Add(&dsSinhVien, {"Le Thi B", "202213546", 2004, 3.8});
    List_Add(&dsSinhVien, {"Tran Duc C", "   202419485", 2006, 2.9});
    cout << "Danh sach ban dau:";
    List_Display(&dsSinhVien);
    cout << "Chieu dai danh sach: " << List_Length(&dsSinhVien) << "\n";
    cout << "So luong SV co GPA > 3.2: " << Count_HighGPA(&dsSinhVien) << "\n";
    List_Sort_GPA_Asc(&dsSinhVien);
    cout << "Danh sach sau khi sap xep GPA tang dan:";
    List_Display(&dsSinhVien);
    cout << "Them SV moi (GPA 2.4) vao danh sach da sap xep...";
    SinhVien svMoi = {"Vu Van D", "202314536", 2005, 2.4};
    List_Insert_Sorted(&dsSinhVien, svMoi);
    List_Display(&dsSinhVien);
    return 0;
}