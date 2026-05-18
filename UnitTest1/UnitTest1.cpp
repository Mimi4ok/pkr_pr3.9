#include "pch.h"
#include "CppUnitTest.h"

#include "../lab3.9/lab3.9.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestTree
{
    TEST_CLASS(UnitTestTree)
    {
    public:

        // ---------------------------
        // ДОПОМІЖНИЙ ПІДРАХУНОК
        // ---------------------------
        int countNodes(Node* root)
        {
            // 1: Перевірка
            if (root == NULL) {
                return 0;
            }

            // 2: Підрахунок
            return 1 + countNodes(root->left) + countNodes(root->right);
        }

        // ---------------------------
        // ТЕСТ СТВОРЕННЯ ВУЗЛА
        // ---------------------------
        TEST_METHOD(TestCreateNode)
        {
            // 1: Створення
            Node* node = createNode(10);

            // 2: Перевірка
            Assert::AreEqual(10, node->data);
            Assert::IsNull(node->left);
            Assert::IsNull(node->right);

            // 3: Видалення
            delete node;
        }

        // ---------------------------
        // ТЕСТ ДОДАВАННЯ В BST
        // ---------------------------
        TEST_METHOD(TestInsertBST)
        {
            // 1: Корінь
            Node* root = NULL;

            // 2: Додавання
            insertBST(root, 50);
            insertBST(root, 30);
            insertBST(root, 70);

            // 3: Перевірка
            Assert::AreEqual(50, root->data);
            Assert::AreEqual(30, root->left->data);
            Assert::AreEqual(70, root->right->data);

            // 4: Очищення
            deleteBranch(root);
        }

        // ---------------------------
        // ТЕСТ ПОШУКУ ІСНУЮЧОГО
        // ---------------------------
        TEST_METHOD(TestSearchExisting)
        {
            // 1: Корінь
            Node* root = NULL;

            // 2: Додавання
            insertBST(root, 40);
            insertBST(root, 20);
            insertBST(root, 60);

            // 3: Пошук
            bool result = searchElement(root, 20);

            // 4: Перевірка
            Assert::IsTrue(result);

            // 5: Очищення
            deleteBranch(root);
        }

        // ---------------------------
        // ТЕСТ ПОШУКУ НЕІСНУЮЧОГО
        // ---------------------------
        TEST_METHOD(TestSearchNotExisting)
        {
            // 1: Корінь
            Node* root = NULL;

            // 2: Додавання
            insertBST(root, 40);
            insertBST(root, 20);
            insertBST(root, 60);

            // 3: Пошук
            bool result = searchElement(root, 100);

            // 4: Перевірка
            Assert::IsFalse(result);

            // 5: Очищення
            deleteBranch(root);
        }

        // ---------------------------
        // ТЕСТ ВИДАЛЕННЯ ЛИСТКА
        // ---------------------------
        TEST_METHOD(TestDeleteLeaf)
        {
            // 1: Корінь
            Node* root = NULL;

            // 2: Додавання
            insertBST(root, 50);
            insertBST(root, 30);
            insertBST(root, 70);

            // 3: Видалення
            root = deleteNode(root, 30);

            // 4: Перевірка
            Assert::IsFalse(searchElement(root, 30));

            // 5: Очищення
            deleteBranch(root);
        }

        // ---------------------------
        // ТЕСТ ВИДАЛЕННЯ З ОДНИМ СИНОМ
        // ---------------------------
        TEST_METHOD(TestDeleteOneChild)
        {
            // 1: Корінь
            Node* root = NULL;

            // 2: Додавання
            insertBST(root, 50);
            insertBST(root, 30);
            insertBST(root, 20);

            // 3: Видалення
            root = deleteNode(root, 30);

            // 4: Перевірка
            Assert::IsFalse(searchElement(root, 30));
            Assert::IsTrue(searchElement(root, 20));

            // 5: Очищення
            deleteBranch(root);
        }

        // ---------------------------
        // ТЕСТ ВИДАЛЕННЯ З ДВОМА СИНАМИ
        // ---------------------------
        TEST_METHOD(TestDeleteTwoChildren)
        {
            // 1: Корінь
            Node* root = NULL;

            // 2: Додавання
            insertBST(root, 50);
            insertBST(root, 30);
            insertBST(root, 70);
            insertBST(root, 60);
            insertBST(root, 80);

            // 3: Видалення
            root = deleteNode(root, 70);

            // 4: Перевірка
            Assert::IsFalse(searchElement(root, 70));
            Assert::IsTrue(searchElement(root, 60));
            Assert::IsTrue(searchElement(root, 80));

            // 5: Очищення
            deleteBranch(root);
        }

        // ---------------------------
        // ТЕСТ ВИДАЛЕННЯ ГІЛКИ
        // ---------------------------
        TEST_METHOD(TestDeleteBranch)
        {
            // 1: Корінь
            Node* root = NULL;

            // 2: Додавання
            insertBST(root, 10);
            insertBST(root, 5);
            insertBST(root, 15);

            // 3: Видалення
            deleteBranch(root);

            // 4: Перевірка
            Assert::IsNull(root);
        }

        // ---------------------------
        // ТЕСТ ПІДРАХУНКУ ВУЗЛІВ
        // ---------------------------
        TEST_METHOD(TestCountNodes)
        {
            // 1: Корінь
            Node* root = NULL;

            // 2: Додавання
            insertBST(root, 10);
            insertBST(root, 5);
            insertBST(root, 15);

            // 3: Підрахунок
            int count = countNodes(root);

            // 4: Перевірка
            Assert::AreEqual(3, count);

            // 5: Очищення
            deleteBranch(root);
        }
    };
}