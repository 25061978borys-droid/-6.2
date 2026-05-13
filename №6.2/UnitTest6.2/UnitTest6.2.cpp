#include "pch.h"
#include "CppUnitTest.h"
#include "../№6.2/Hex.h" // Вкажіть правильний шлях до вашого заголовочного файлу
#include "../№6.2/Hex.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest62
{
	TEST_CLASS(UnitTest62)
	{
	public:

		// Тест конструктора та методу toDouble
		TEST_METHOD(TestConstructorAndConversion)
		{
			Hex h("1A"); // 1*16 + 10 = 26
			Assert::AreEqual(26.0, h.toDouble());
		}

		// Тест додавання
		TEST_METHOD(TestAddition)
		{
			Hex a("F");  // 15
			Hex b("1");  // 1
			Hex sum = a + b; // 16 (в шістнадцятковій це 10)

			Assert::AreEqual(std::string("10"), sum.toString());
		}

		// Тест винятку при неправильному індексі
		TEST_METHOD(TestIndexOutOfBoundsException)
		{
			Hex h("ABC");
			auto func = [&h] {
				return h[99]; // Індекс, якого не існує
				};

			Assert::ExpectException<std::out_of_range>(func);
		}

		// Тест порівняння
		TEST_METHOD(TestComparison)
		{
			Hex a("ABC");
			Hex b("123");

			Assert::IsTrue(a > b);
			Assert::IsFalse(a == b);
		}

		// Тест віднімання
		TEST_METHOD(TestSubtraction)
		{
			Hex a("100");
			Hex b("1");
			Hex diff = a - b;

			Assert::AreEqual(std::string("FF"), diff.toString());
		}
	};
}