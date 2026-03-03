#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР РІ-13 Резниченко ЛР-3.4.рек/ПКР РІ-13 Резниченко ЛР-3.4.рек.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
        TEST_METHOD(TestRemoveInMiddle)
        {
            // 1. Підготовка: Створюємо кільцевий список 1 -> 2 -> 3
            Node* head = new Node{ 1, nullptr };
            Node* second = new Node{ 2, nullptr };
            Node* third = new Node{ 3, nullptr };

            head->next = second;
            second->next = third;
            third->next = head; // Замикаємо коло

            // 2. Дія: Видаляємо елемент ПІСЛЯ ключа "1" (має видалити "2")
            int key = 1;
            removeAfterKeyRecursive(head, head, key, head);

            // 3. Перевірка:
            // Тепер head (1) має вказувати на third (3)
            Assert::AreEqual(1, head->data);
            Assert::AreEqual(3, head->next->data);

            // Перевіряємо, що коло не розірвано: 3 вказує на 1
            Assert::IsTrue(head->next->next == head);

            // Очищення пам'яті (важливо для тестів)
            delete head->next; // видаляємо 3
            delete head;       // видаляємо 1
        }
	};
}
