#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class Lista_Enlazada {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& d, Node* n = nullptr) : data(d), next(n) {}
    };
    Node* head;

public:
    Lista_Enlazada() : head(nullptr) {}

    T front() const {
        if (!head) throw out_of_range("front(): lista vacia");
        return head->data;
    }

    T back() const {
        if (!head) throw out_of_range("back(): lista vacia");
        Node* temp = head;
        while (temp->next) temp = temp->next;
        return temp->data;
    }

    void push_front(const T& x) {
        head = new Node(x, head);
    }

    void push_back(const T& x) {
        Node* nuevo = new Node(x);
        if (!head) { head = nuevo; return; }
        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = nuevo;
    }

    T pop_front() {
        if (!head) throw out_of_range("pop_front(): lista vacia");
        Node* old = head;
        T val = old->data;
        head = old->next;
        delete old;
        return val;
    }

    T pop_back() {
        if (!head) throw out_of_range("pop_back(): lista vacia");
        if (!head->next) {
            T val = head->data;
            delete head;
            head = nullptr;
            return val;
        }
        Node* temp = head;
        while (temp->next->next) temp = temp->next;
        Node* last = temp->next;
        T val = last->data;
        temp->next = nullptr;
        delete last;
        return val;
    }

    T operator[](int indice) const {
        const Node* temp = head;
        for (int i = 0; i < indice && temp; ++i) temp = temp->next;
        return temp->data;
    }

    bool empty() const {
        return head == nullptr;
    }

    int size() const {
        int tamaño = 0;
        Node* temp = head;
        while (temp) {
            ++tamaño; temp = temp->next;
        }
        return tamaño;
    }


    void clear() {
        if (!head)  throw out_of_range("pop_front(): lista vacia");
        Node* temp2 = head;
        while (temp2->next) {
            Node* temp = temp2;
            temp2 = temp2->next;
            delete temp;
        }
    }


    void sort() {
        if (!head || !head->next) return;
        Node ficticio(T{}, nullptr);
        Node* actual = head;
        while (actual) {
            Node* siguiente = actual->next;
            Node* previo = &ficticio;
            while (previo->next && previo->next->data <= actual->data)
                previo = previo->next;
            actual->next = previo->next;
            previo->next = actual;
            actual = siguiente;
        }
        head = ficticio.next;
    }

    void reverse() {
    Node* nuevaCabeza = nullptr;
    Node* actual = head;
    while (actual) {
        Node* siguiente = actual->next;
        actual->next = nuevaCabeza;
        nuevaCabeza = actual;
        actual = siguiente;
    }
    head = nuevaCabeza;
    }
};
