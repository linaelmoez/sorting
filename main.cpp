
#include <iostream>
using namespace std;

struct node {
    int data;
    node* next;
    node* prev;
};

class linkedList {

    node* head;
    node* tail;

public:

    linkedList() {
        head = nullptr;
        tail = nullptr;
    }

    ~linkedList() {

        node* temp;

        while(head != nullptr) {
            temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
    }

    linkedList(const linkedList& other) {

        head = nullptr;
        tail = nullptr;

        node* temp = other.head;

        while(temp != nullptr) {
            push(temp->data);
            temp = temp->next;
        }
    }

    linkedList& operator=(const linkedList& other) {

        if(this == &other)
            return *this;

        while(head != nullptr) {
            node* temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;

        node* temp = other.head;

        while(temp != nullptr) {
            push(temp->data);
            temp = temp->next;
        }

        return *this;
    }

    void push(int value) {

        node* newnode = new node;

        newnode->data = value;
        newnode->next = nullptr;
        newnode->prev = nullptr;

        if(head == nullptr) {
            head = newnode;
            tail = newnode;
            return;
        }

        tail->next = newnode;
        newnode->prev = tail;
        tail = newnode;
    }


    // Get Count
    int GetCount() {

        int counter = 0;
        node* current = head;

        while(current != nullptr) {
            counter++;
            current = current->next;
        }

        return counter;
    }

    // Get Data By Index (0-based)
    int GetDataByIndex(int index) {

        if(index < 0 || index >= GetCount()) {
            cout << "INVALID INDEX" << endl;
            return -1;
        }

        node* current = head;

        for(int i = 0; i < index; i++) {
            current = current->next;
        }

        return current->data;
    }

    // Get Node By Index
    node* GetNodeByIndex(int index) {

        if(index < 0 || index >= GetCount())
            return nullptr;

        node* current = head;

        for(int i = 0; i < index; i++) {
            current = current->next;
        }

        return current;
    }

    // Display
    void display() {

        if(head == nullptr) {
            cout << "List is empty" << endl;
            return;
        }

        node* current = head;

        while(current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }

        cout << endl;
    }

    // Bubble Sort
    void BubbleSort() {

        if(head == nullptr)
            return;

        for(node* i = head; i->next != nullptr; i = i->next) {

            for(node* j = head; j->next != nullptr; j = j->next) {

                if(j->data > j->next->data) {
                    swap(j->data, j->next->data);
                }
            }
        }
    }

    // Selection Sort
    void SelectionSort() {

        for(node* i = head; i != nullptr; i = i->next) {

            node* min = i;

            for(node* j = i->next; j != nullptr; j = j->next) {

                if(j->data < min->data) {
                    min = j;
                }
            }

            swap(i->data, min->data);
        }
    }

    int BinarySearch(int value) {

        int left = 0;
        int right = GetCount() - 1;

        while(left <= right) {

            int mid = left + (right - left) / 2;

            node* middle = GetNodeByIndex(mid);

            if(middle->data == value) {
                return mid;
            }

            else if(middle->data < value) {
                left = mid + 1;
            }

            else {
                right = mid - 1;
            }
        }

        return -1;
    }

};


int main() {

    linkedList l1;

    l1.push(40);
    l1.push(10);
    l1.push(50);
    l1.push(20);
    l1.push(30);

    l1.display();

    l1.BubbleSort();
    cout << "Bubble Sort: ";
    l1.display();

    l1.SelectionSort();
    cout << "Selection Sort: ";
    l1.display();


    int result = l1.BinarySearch(30);

    if(result != -1)
        cout << "Index: " << result << endl;
    else
        cout << "NOT FOUND" << endl;


    return 0;
}