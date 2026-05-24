#ifndef TTEXT_H
#define TTEXT_H

#include <string>
#include "TTextProperties.h"
using namespace std;

enum ELevel
{
    TEXT = 0,
    PARAGRAPH = 1,
    WORD = 2,
    LETTER = 3,
    UNDEFINED = 4
};

class TText
{
protected:
    ELevel level;
    char data;
    TText* left;
    TText* right;
    TText* down;
    TText* parent;
    TTextProperties properties;

public:
    // Конструкторы
    TText(ELevel _level);
    TText(string _data);
    TText(char _data);
    TText(const TText& p);
    
    // Деструктор
    ~TText();

    // Статические методы
    static TText* FromString(const string& text);

    // Методы для работы с данными
    string ToString();
    TText* Clone();
    
    // Геттеры для навигации
    TText* GetLeft();
    TText* GetRight();
    TText* GetDown();
    TText* GetParent();
    
    // Работа со свойствами
    TTextProperties& GetProperties();
    void SetProperties(const TTextProperties& prop);
    
    // Поиск
    TText& Find(string prop);

    // Сеттеры для навигации
    void SetLeft(TText* p);
    void SetRight(TText* p);
    void SetDown(TText* p);
    void SetParent(TText* p);

    // Получение уровня
    ELevel GetLevel();
    
    // Получение данных
    char GetData();
    void SetData(char _data);
    void SetLevel(ELevel _level);
};

#endif // TTEXT_H