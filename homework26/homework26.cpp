// homework26.cpp: определяет точку входа для приложения.
//

#include "homework26.h"

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
#include <utility>
//task
 /*Частотный словарь
Ввод: N (1…1e5), затем N слов (строки без пробелов).

Вывод: K самых частых слов (K задаётся отдельно), сортировка по убыванию частоты, при равенстве — лексикографически.

Требования:
Использовать std::unordered_map<std::string,int> для подсчёта.

Перед чтением вызвать reserve(N).

Не использовать operator[] для инкремента, если ключей много и важна скорость — сравнить m.try_emplace(word, 0).first->second++ vs m[word]++.

Проверка: на входе 7 | a a b a c c c, при K=2 → c 3, a 3.*/
class FrequencyDictionary 
{
private:
    std::unordered_map<std::string, int> word_count;

public:
    // Резервирование памяти
    void reserve(size_t n) 
    {
        word_count.reserve(n);
    }

    // Метод 1: Использование try_emplace (более безопасный)
    void addWordTryEmplace(const std::string& word) 
    {
        auto [it, inserted] = word_count.try_emplace(word, 0);
        it->second++;
    }

    // Метод 2: Использование operator[] (более простой)
    void addWordOperator(const std::string& word) 
    {
        word_count[word]++;
    }

    // Получение K самых частых слов
    std::vector<std::pair<std::string, int>> getTopK(int k) 
    {
        std::vector<std::pair<std::string, int>> result;
        
        // Копируем все элементы в вектор для сортировки
        for (const auto& [word, count] : word_count) 
        {
            result.emplace_back(word, count);
        }

        // Сортировка: по убыванию частоты, при равенстве - лексикографически
        std::sort(result.begin(), result.end(), 
            [](const auto& a, const auto& b) 
            {
                if (a.second != b.second) 
                {
                    return a.second > b.second; // по убыванию частоты
                }
                return a.first < b.first; // лексикографически
            });

        // Оставляем только K элементов
        if (k < result.size()) 
        {
            result.resize(k);
        }

        return result;
    }

    // Для тестирования производительности
    size_t size() const 
    {
        return word_count.size();
    }
};

int main() 
{
    setlocale(LC_ALL, "Rus");
    int N, K;
    
    // Ввод количества слов
    std::cout << "Введите количество слов N: ";
    std::cin >> N;
    
    std::cout << "Введите K для топ слов: ";
    std::cin >> K;

    FrequencyDictionary dict;
    dict.reserve(N); // Резервируем память заранее

    std::string word;
    
    std::cout << "Введите " << N << " слов:" << "\n";
    
    // Тестируем оба метода
    FrequencyDictionary dictTryEmplace;
    FrequencyDictionary dictOperator;
    
    dictTryEmplace.reserve(N);
    dictOperator.reserve(N);

    for (int i = 0; i < N; ++i) 
    {
        std::cin >> word;
        
        // Используем try_emplace для основного словаря
        dict.addWordTryEmplace(word);
        
        // Для сравнения производительности
        dictTryEmplace.addWordTryEmplace(word);
        dictOperator.addWordOperator(word);
    }

    // Получаем и выводим результат
    auto topWords = dict.getTopK(K);
    
    std::cout << "\nТоп-" << K << " самых частых слов:" << "\n";
    for (const auto& [word, count] : topWords) 
    {
        std::cout << word << " " << count << "\n";
    }

    // Сравнение методов (для демонстрации)
    std::cout << "\nСравнение методов подсчета:" << "\n";
    std::cout << "try_emplace: " << dictTryEmplace.size() << " уникальных слов" << "\n";
    std::cout << "operator[]: " << dictOperator.size() << " уникальных слов" << "\n";

    // Проверка на тестовых данных
    if (N == 7) 
    {
        std::cout << "\nПроверка на тестовых данных (a a b a c c c, K=2):" << "\n";
        FrequencyDictionary testDict;
        testDict.reserve(7);
        
        std::vector<std::string> testWords = {"a", "a", "b", "a", "c", "c", "c"};
        for (const auto& w : testWords) 
        {
            testDict.addWordTryEmplace(w);
        }
        
        auto testResult = testDict.getTopK(2);
        for (const auto& [w, c] : testResult) 
        {
            std::cout << w << " " << c << "\n";
        }
    }

    return 0;
}