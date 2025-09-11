#include <stdexcept>

template <typename T>
class Circular_doubly_linked_list {
    struct Node {
        T data;
        Node* next;
        Node* prev;
        Node(const T& v = T()) : data(v), next(nullptr), prev(nullptr) {}
    };

    Node* head;

public:

    T front() const {
        if (empty()) throw std::out_of_range("list is empty");
        return head->next->data;
    }

    T back() const {
        if (empty()) throw std::out_of_range("list is empty");
        return head->prev->data;
    }

    void push_front(const T& x) {
        Node* nuevo = new Node(x);
        Node* first = head->next;
        head->next = nuevo;  nuevo->prev = head;
        nuevo->next = first; first->prev = nuevo;
    }

    void push_back(const T& x) {
        Node* nuevo = new Node(x);
        Node* last = head->prev;
        last->next = nuevo;  nuevo->prev = last;
        nuevo->next = head;  head->prev = nuevo;
    }

    T pop_front() {
        if (empty()) throw std::out_of_range("list is empty");
        Node* first = head->next;
        T out = first->data;
        head->next = first->next;
        first->next->prev = head;
        delete first;
        return out;
    }

    T pop_back() {
        if (empty()) throw std::out_of_range("list is empty");
        Node* last = head->prev;
        T out = last->data;
        last->prev->next = head;
        head->prev = last->prev;
        delete last;
        return out;
    }


    void insert(const T& x, int pos) {
        Node* temp = head->next;
        int i = 0;
        while (i < pos && temp != head) {
            temp = temp->next; ++i;
        }

        Node* nd = new Node(x);
        Node* left = temp->prev;
        left->next = nd;  nd->prev = left;
        nd->next = temp;  temp->prev = nd;
    }

    void remove(int pos) {
        Node* temp = head->next;
        int i = 0;
        while (i < pos && temp != head) {
            temp = temp->next; ++i;
        }
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        delete temp;
    }

    T operator[](int pos) {
        Node* temp = head->next;
        int i = 0;
        while (i < pos && temp != head) {
            temp = temp->next; ++i;
        }
        return temp->data;
    }

    bool empty() {
        return head->next == head;
    }

    int size() {
        int tamaño = 0;
        for (Node* temp = head->next; temp != head; temp = temp->next) ++tamaño;
        return tamaño;
    }

    void clear() {
        Node* temp = head->next;
        while (temp != head) {
            Node* nxt = temp->next;
            delete temp;
            temp = nxt;
        }
        head->next = head;
        head->prev = head;
    }

    void reverse() {
        Node* temp = head;
        do {
            Node* nxt = temp->next;
            temp->next = temp->prev;
            temp->prev = nxt;
            temp = nxt;
        } while (temp != head);
    }
};
