#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#ifdef _MSC_VER
#pragma execution_character_set("utf-8")
#endif

int find_substring_light_rabin_karp(const std::string& source, const std::string& substring)
{
    std::size_t n = source.size();
    std::size_t k = substring.size();
    if (k > n)
    {
        return -1;
    }

    long long hash = 0;
    long long substring_hash = 0;
    for (std::size_t i = 0; i < k; i++)
    {
        hash += source[i];
        substring_hash += substring[i];
    }

    for (std::size_t i = 0; i <= n - k; i++)
    {
        if (i > 0)
        {
            hash -= source[i - 1];
            hash += source[i + k - 1];
        }

        if (hash == substring_hash)
        {
            std::size_t j = 0;
            while (j < k && source[i + j] == substring[j])
            {
                j++;
            }
            if (j == k)
            {
                return static_cast<int>(i);
            }
        }
    }
    return -1;
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    std::string source, substring;
    std::cout << "Введите строку, в которой будет осуществляться поиск: ";
    std::getline(std::cin, source);

    do
    {
        std::cout << "Введите подстроку, которую нужно найти: ";
        if (!std::getline(std::cin, substring))
        {
            break;
        }

        int index = find_substring_light_rabin_karp(source, substring);
        if (index == -1)
        {
            std::cout << "Подстрока " << substring << " не найдена\n";
        }
        else
        {
            std::cout << "Подстрока " << substring << " найдена по индексу " << index << '\n';
        }
    } while (substring != "exit");

    return 0;
}
