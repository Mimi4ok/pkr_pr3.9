// lab3.9.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <ctime>

using namespace std;

// ---------------------------
// СТРУКТУРА ВУЗЛА ДЕРЕВА
// ---------------------------
struct Node {
    int data;
    Node* left;
    Node* right;
};

// ---------------------------
// 1. СТВОРЕННЯ ВУЗЛА
// ---------------------------
Node* createNode(int value) {
    // 1: Виділення
    Node* newNode = new Node;

    // 2: Запис
    newNode->data = value;

    // 3: Ініціалізація
    newNode->left = NULL;
    newNode->right = NULL;

    // 4: Повернення
    return newNode;
}

// ---------------------------
// 2. ДОДАВАННЯ В BST
// ---------------------------
void insertBST(Node*& root, int value) {

    // 1: Перевірка
    if (root == NULL) {

        // 2: Створення
        root = createNode(value);

        // 3: Вихід
        return;
    }

    // 4: Порівняння
    if (value < root->data) {

        // 5: Рекурсія
        insertBST(root->left, value);
    }
    else {

        // 6: Рекурсія
        insertBST(root->right, value);
    }
}

// ---------------------------
// 3. СТВОРЕННЯ ЗВИЧАЙНОГО ДЕРЕВА
// ---------------------------
void createBinaryTree(Node*& root, int count) {

    // 1: Цикл
    for (int i = 0; i < count; i++) {

        // 2: Генерація
        int value = rand() % 100;

        // 3: Додавання
        insertBST(root, value);
    }
}

// ---------------------------
// 4. ВИВІД ДЕРЕВА
// ---------------------------
void printTree(Node* root, int space = 0) {

    // 1: Перевірка
    if (root == NULL) {
        return;
    }

    // 2: Зсув
    space += 5;

    // 3: Право
    printTree(root->right, space);

    // 4: Відступ
    for (int i = 5; i < space; i++) {
        cout << " ";
    }

    // 5: Вивід
    cout << root->data << endl;

    // 6: Ліво
    printTree(root->left, space);
}

// ---------------------------
// 5. ПОШУК ЕЛЕМЕНТА
// ---------------------------
bool searchElement(Node* root, int k) {

    // 1: Перевірка
    if (root == NULL) {
        return false;
    }

    // 2: Збіг
    if (root->data == k) {
        return true;
    }

    // 3: Ліво
    if (k < root->data) {
        return searchElement(root->left, k);
    }

    // 4: Право
    return searchElement(root->right, k);
}

// ---------------------------
// 6. ПОШУК МІНІМУМУ
// ---------------------------
Node* findMin(Node* root) {

    // 1: Цикл
    while (root->left != NULL) {

        // 2: Перехід
        root = root->left;
    }

    // 3: Повернення
    return root;
}

// ---------------------------
// 7. ВИДАЛЕННЯ ВУЗЛА
// ---------------------------
Node* deleteNode(Node* root, int value) {

    // 1: Перевірка
    if (root == NULL) {
        return NULL;
    }

    // 2: Пошук
    if (value < root->data) {

        // 3: Ліво
        root->left = deleteNode(root->left, value);
    }
    else if (value > root->data) {

        // 4: Право
        root->right = deleteNode(root->right, value);
    }
    else {

        // -------------------
        // Випадок 1: Немає дітей
        // -------------------
        if (root->left == NULL && root->right == NULL) {

            // 5: Видалення
            delete root;

            // 6: Обнулення
            return NULL;
        }

        // -------------------
        // Випадок 2: Один нащадок
        // -------------------
        if (root->left == NULL) {

            // 7: Збереження
            Node* temp = root->right;

            // 8: Видалення
            delete root;

            // 9: Повернення
            return temp;
        }

        if (root->right == NULL) {

            // 10: Збереження
            Node* temp = root->left;

            // 11: Видалення
            delete root;

            // 12: Повернення
            return temp;
        }

        // -------------------
        // Випадок 3: Два нащадки
        // -------------------

        // 13: Мінімум
        Node* temp = findMin(root->right);

        // 14: Копіювання
        root->data = temp->data;

        // 15: Видалення
        root->right = deleteNode(root->right, temp->data);
    }

    // 16: Повернення
    return root;
}

// ---------------------------
// 8. ВИДАЛЕННЯ ГІЛКИ
// ---------------------------
void deleteBranch(Node*& root) {

    // 1: Перевірка
    if (root == NULL) {
        return;
    }

    // 2: Ліво
    deleteBranch(root->left);

    // 3: Право
    deleteBranch(root->right);

    // 4: Видалення
    delete root;

    // 5: Обнулення
    root = NULL;
}

// ---------------------------
// 9. ПІДРАХУНОК ВУЗЛІВ
// ---------------------------
int countNodes(Node* root) {

    // 1: Перевірка
    if (root == NULL) {
        return 0;
    }

    // 2: Підрахунок
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// ---------------------------
// 10. ЗАПИС У МАСИВ
// ---------------------------
void storeInorder(Node* root, int arr[], int& index) {

    // 1: Перевірка
    if (root == NULL) {
        return;
    }

    // 2: Ліво
    storeInorder(root->left, arr, index);

    // 3: Запис
    arr[index++] = root->data;

    // 4: Право
    storeInorder(root->right, arr, index);
}

// ---------------------------
// 11. БАЛАНСУВАННЯ
// ---------------------------
Node* buildBalanced(int arr[], int start, int end) {

    // 1: Перевірка
    if (start > end) {
        return NULL;
    }

    // 2: Середина
    int mid = (start + end) / 2;

    // 3: Створення
    Node* root = createNode(arr[mid]);

    // 4: Ліво
    root->left = buildBalanced(arr, start, mid - 1);

    // 5: Право
    root->right = buildBalanced(arr, mid + 1, end);

    // 6: Повернення
    return root;
}

// ---------------------------
// 12. БАЛАНСУВАННЯ BST
// ---------------------------
void balanceBST(Node*& root) {

    // 1: Підрахунок
    int n = countNodes(root);

    // 2: Масив
    int* arr = new int[n];

    // 3: Індекс
    int index = 0;

    // 4: Запис
    storeInorder(root, arr, index);

    // 5: Видалення
    deleteBranch(root);

    // 6: Побудова
    root = buildBalanced(arr, 0, n - 1);

    // 7: Очищення
    delete[] arr;
}

// ---------------------------
// ГОЛОВНА ФУНКЦІЯ
// ---------------------------
int main() {

    // 1: Ініціалізація
    srand(time(NULL));

    // 2: Корінь
    Node* root = NULL;

    // 3: Змінні
    int choice;
    int value;
    int count;

    do {

        cout << "\n========== MENU ==========\n";
        cout << "1. Create BST\n";
        cout << "2. Print tree\n";
        cout << "3. Add element\n";
        cout << "4. Search element\n";
        cout << "5. Delete element\n";
        cout << "6. Balance BST\n";
        cout << "7. Delete whole tree\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {

        case 1:

            // 1: Ввід
            cout << "Count: ";
            cin >> count;

            // 2: Створення
            createBinaryTree(root, count);

            cout << "Tree created!\n";
            break;

        case 2:

            // 1: Вивід
            printTree(root);
            break;

        case 3:

            // 1: Ввід
            cout << "Value: ";
            cin >> value;

            // 2: Додавання
            insertBST(root, value);

            cout << "Added!\n";
            break;

        case 4:

            // 1: Ввід
            cout << "Search value: ";
            cin >> value;

            // 2: Пошук
            if (searchElement(root, value)) {
                cout << "Element found!\n";
            }
            else {
                cout << "Element NOT found!\n";
            }

            break;

        case 5:

            // 1: Ввід
            cout << "Delete value: ";
            cin >> value;

            // 2: Видалення
            root = deleteNode(root, value);

            cout << "Deleted!\n";
            break;

        case 6:

            // 1: Балансування
            balanceBST(root);

            cout << "Balanced!\n";
            break;

        case 7:

            // 1: Видалення
            deleteBranch(root);

            cout << "Tree deleted!\n";
            break;

        case 0:

            // 1: Завершення
            cout << "Exit...\n";
            break;

        default:

            // 1: Помилка
            cout << "Wrong choice!\n";
        }

    } while (choice != 0);

    // 1: Очищення
    deleteBranch(root);

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
