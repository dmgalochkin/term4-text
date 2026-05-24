#include "TText.h"
#include <iostream>

using namespace std;

void demonstrateBasicUsage()
{
    cout << "=== Демонстрация базового использования ===" << endl;
    
    // Создание узла с уровнем
    TText paragraph(PARAGRAPH);
    paragraph.SetData('1');
    cout << "Параграф: " << paragraph.ToString() << endl;
    
    // Создание узла из символа
    TText letter('A');
    cout << "Буква: " << letter.ToString() << endl;
    
    cout << endl;
}

void demonstrateProperties()
{
    cout << "=== Демонстрация свойств форматирования ===" << endl;
    
    TText text('B');
    TTextProperties& props = text.GetProperties();
    
    // Установка свойств
    props.SetProperty(ETextFlags::Bold);
    props.SetProperty(ETextFlags::Italic);
    
    cout << "Текст с форматированием: " << text.ToString() << endl;
    
    // Снятие свойства
    props.UnsetProperty(ETextFlags::Bold);
    cout << "После снятия Bold: " << text.ToString() << endl;
    
    cout << endl;
}

void demonstrateFromString()
{
    cout << "=== Демонстрация парсинга строки ===" << endl;
    
    string testText = "Первый параграф с несколькими словами\nВторой параграф тоже с текстом\nТретий короткий";
    
    cout << "Исходная строка:" << endl;
    cout << "\"" << testText << "\"" << endl << endl;
    
    // Парсим строку в иерархическую структуру
    TText* root = TText::FromString(testText);
    
    cout << "Результат парсинга (ToString):" << endl;
    cout << "\"" << root->ToString() << "\"" << endl << endl;
    
    // Проверяем структуру
    cout << "Структура:" << endl;
    cout << "- " << "TEXT (root)" << endl;
    
    TText* paragraph = root->GetDown();
    int paragraphNum = 1;
    while (paragraph != nullptr)
    {
        cout << "  - PARAGRAPH " << paragraphNum << endl;
        
        TText* word = paragraph->GetDown();
        int wordNum = 1;
        while (word != nullptr)
        {
            cout << "    - WORD " << wordNum << ": ";
            
            TText* letter = word->GetDown();
            while (letter != nullptr)
            {
                cout << letter->GetData();
                letter = letter->GetRight();
            }
            cout << endl;
            
            word = word->GetRight();
            wordNum++;
        }
        
        paragraph = paragraph->GetRight();
        paragraphNum++;
    }
    
    delete root;
    cout << endl;
}

void demonstrateRoundTrip()
{
    cout << "=== Демонстрация обратного преобразования ===" << endl;
    
    string original = "Hello world\nThis is test\nFinal line";
    
    cout << "Оригинальная строка: \"" << original << "\"" << endl;
    
    TText* parsed = TText::FromString(original);
    string reconstructed = parsed->ToString();
    
    cout << "Восстановленная строка: \"" << reconstructed << "\"" << endl;
    cout << "Совпадают: " << (original == reconstructed ? "ДА" : "НЕТ") << endl;
    
    delete parsed;
    cout << endl;
}

int main()
{
    cout << "Лабораторная работа: Класс ноды иерархического списка" << endl;
    cout << "======================================================" << endl << endl;
    
    try
    {
        demonstrateBasicUsage();
        demonstrateProperties();
        demonstrateFromString();
        demonstrateRoundTrip();
        
        cout << "Демонстрация завершена успешно!" << endl;
    }
    catch (const exception& e)
    {
        cout << "Ошибка: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}