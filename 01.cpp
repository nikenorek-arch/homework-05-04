#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

int simple_string_hash(const std::string& s)
{
    int hash = 0;
    for (unsigned char c : s)
    {
        hash += c;
    }
    return hash;
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    std::string s;
    do
    {
        std::cout << "Введите строку: ";
        if (!std::getline(std::cin, s))
        {
            break;
        }

        std::cout << "Наивный хэш строки " << s << " = " << simple_string_hash(s) << '\n';
    } while (s != "exit");

    return 0;
}
