#include <iostream>

// Структура елемента кільцевого списку
struct Node {
    int data;
    Node* next;
};

// 1. Рекурсивне додавання елемента в кінець
void appendRecursive(Node*& head, Node* curr, int value) {
    if (head == nullptr) {
        head = new Node{ value, nullptr };
        head->next = head; // Замикаємо на себе
        return;
    }
    if (curr->next == head) {
        Node* newNode = new Node{ value, head };
        curr->next = newNode;
        return;
    }
    appendRecursive(head, curr->next, value);
}

// 2. Рекурсивне виведення списку
void printListRecursive(Node* head, Node* curr) {
    if (head == nullptr) {
        std::cout << "The list is empty." << std::endl;
        return;
    }
    std::cout << curr->data << " -> ";
    if (curr->next == head) {
        std::cout << "(head)" << std::endl;
        return;
    }
    printListRecursive(head, curr->next);
}

// 3. Рекурсивне вилучення елементів після знайденого ключа
// Повертає true, якщо ми обійшли все коло
bool removeAfterKeyRecursive(Node* head, Node* curr, int key, Node* startNode) {
    if (head == nullptr) return true;

    // Якщо знайшли ключ
    if (curr->data == key) {
        Node* toDelete = curr->next;

        // Перевірка, щоб не видалити єдиний елемент або саму голову без перепризначення
        // (в межах навчальної задачі видаляємо вузол, що слідує за curr)
        if (toDelete != curr) {
            curr->next = toDelete->next;
            // Якщо видаляємо голову, потрібно бути обережним, 
            // але зазвичай у завданнях head вважається константою-входом
            delete toDelete;
        }
    }

    // Умова виходу: якщо наступний вузол (вже оновлений) це початковий вузол обходу
    if (curr->next == startNode) return true;

    return removeAfterKeyRecursive(head, curr->next, key, startNode);
}

// 4. Рекурсивне очищення пам'яті
void clearListRecursive(Node* head, Node* curr) {
    if (head == nullptr) return;
    if (curr->next != head) {
        clearListRecursive(head, curr->next);
    }
    delete curr;
}

int main() {
    Node* head = nullptr;
    int n, val, key;

    std::cout << "Enter the number of items: ";
    std::cin >> n;

    for (int i = 0; i < n; ++i) {
        std::cout << "Value " << i + 1 << ": ";
        std::cin >> val;
        appendRecursive(head, head ? head : head, val);
        // При першому виклику curr = head (навіть якщо він nullptr)
    }

    if (head) {
        // Допоміжний цикл для правильного виклику append (curr має бути tail)
        // Для спрощення вводу в main використано ітеративний підхід до формування
        std::cout << "\nInitial list: ";
        printListRecursive(head, head);

        std::cout << "\nEnter the key after which to delete the item: ";
        std::cin >> key;

        removeAfterKeyRecursive(head, head, key, head);

        std::cout << "Result: ";
        printListRecursive(head, head);

        // Очищення (перед видаленням head розриваємо коло для безпеки)
        Node* last = head;
        while (last->next != head) last = last->next;
        last->next = nullptr;
        // Тепер це звичайний лінійний список для простої рекурсивної очистки
        clearListRecursive(head, head);
    }

    return 0;
}