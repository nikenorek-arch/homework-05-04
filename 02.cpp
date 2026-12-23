#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

int real_string_hash(const std::string& s, int p, int n)
{
    long long hash = 0;
    long long mult = 1;
    // Беру остаток на каждом шаге, чтобы избежать переполнения.
    for (unsigned char c : s)
    {
        hash = (hash + c * mult) % n;
        mult = mult * p % n;
    }
    return static_cast<int>(hash);
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    int p, n;
    std::cout << "Введите p: ";
    if (!(std::cin >> p) || p < 2)
    {
        return 1;
    }

    std::cout << "Введите n: ";
    if (!(std::cin >> n) || n <= 0)
    {
        return 1;
    }

    std::string s;
    std::getline(std::cin, s);
    do
    {
        std::cout << "Введите строку: ";
        if (!std::getline(std::cin, s))
        {
            break;
        }

        std::cout << "Хэш строки " << s << " = " << real_string_hash(s, p, n) << '\n';
    } while (s != "exit");

    return 0;
}
