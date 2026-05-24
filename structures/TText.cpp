#include "TText.h"
#include <iostream>
#include <sstream>
#include <vector>

// TText implementation
TText::TText(ELevel _level) : level(_level), data('\0'), left(nullptr), right(nullptr), down(nullptr), parent(nullptr) {}

TText::TText(string _data) : level(WORD), left(nullptr), right(nullptr), down(nullptr), parent(nullptr)
{
    if (!_data.empty())
    {
        data = _data[0];
        // Создаем иерархию для строки
        if (_data.length() > 1)
        {
            TText* current = this;
            for (size_t i = 1; i < _data.length(); ++i)
            {
                TText* nextLetter = new TText(_data[i]);
                current->SetRight(nextLetter);
                current = nextLetter;
            }
        }
    }
    else
    {
        data = '\0';
    }
}

TText::TText(char _data) : level(LETTER), data(_data), left(nullptr), right(nullptr), down(nullptr), parent(nullptr) {}

TText::TText(const TText& p) : level(p.level), data(p.data), properties(p.properties)
{
    left = nullptr;
    right = nullptr;
    down = nullptr;
    parent = nullptr;
    
    // Глубокое копирование связанных узлов
    if (p.left != nullptr)
        left = p.left->Clone();
    if (p.right != nullptr)
        right = p.right->Clone();
    if (p.down != nullptr)
        down = p.down->Clone();
}

TText::~TText()
{
    // Освобождаем память только для узлов, которые мы создали
    // Не удаляем узлы, если мы не являемся их владельцем
}

TText* TText::FromString(const string& text)
{
    if (text.empty())
        return new TText(TEXT);
    
    // Создаем корневой узел TEXT
    TText* root = new TText(TEXT);
    
    // Разбиваем текст на параграфы по символу '\n'
    vector<string> paragraphs;
    stringstream ss(text);
    string paragraph;
    
    while (getline(ss, paragraph, '\n'))
    {
        if (!paragraph.empty())
            paragraphs.push_back(paragraph);
    }
    
    if (paragraphs.empty())
        return root;
    
    TText* prevParagraph = nullptr;
    
    for (size_t i = 0; i < paragraphs.size(); ++i)
    {
        // Создаем узел параграфа
        TText* paragraphNode = new TText(PARAGRAPH);
        
        if (prevParagraph == nullptr)
        {
            // Первый параграф - связываем с корнем
            root->SetDown(paragraphNode);
        }
        else
        {
            // Последующие параграфы - связываем справа
            prevParagraph->SetRight(paragraphNode);
        }
        
        // Разбиваем параграф на слова по пробелу
        stringstream wordStream(paragraphs[i]);
        string word;
        TText* prevWord = nullptr;
        
        while (wordStream >> word)
        {
            if (!word.empty())
            {
                // Создаем узел слова
                TText* wordNode = new TText(WORD);
                
                if (prevWord == nullptr)
                {
                    // Первое слово - связываем с параграфом
                    paragraphNode->SetDown(wordNode);
                }
                else
                {
                    // Последующие слова - связываем справа
                    prevWord->SetRight(wordNode);
                }
                
                // Создаем буквы для слова
                TText* prevLetter = nullptr;
                for (size_t j = 0; j < word.length(); ++j)
                {
                    TText* letterNode = new TText(word[j]);
                    
                    if (prevLetter == nullptr)
                    {
                        // Первая буква - связываем со словом
                        wordNode->SetDown(letterNode);
                    }
                    else
                    {
                        // Последующие буквы - связываем справа
                        prevLetter->SetRight(letterNode);
                    }
                    
                    prevLetter = letterNode;
                }
                
                prevWord = wordNode;
            }
        }
        
        prevParagraph = paragraphNode;
    }
    
    return root;
}

string TText::ToString()
{
    stringstream ss;
    
    if (level == TEXT)
    {
        // Для уровня TEXT собираем всю структуру в строку
        TText* currentParagraph = down;
        while (currentParagraph != nullptr)
        {
            if (currentParagraph->level == PARAGRAPH)
            {
                // Собираем параграф
                TText* currentWord = currentParagraph->down;
                while (currentWord != nullptr)
                {
                    if (currentWord->level == WORD)
                    {
                        // Собираем слово
                        TText* currentLetter = currentWord->down;
                        while (currentLetter != nullptr)
                        {
                            if (currentLetter->level == LETTER && currentLetter->data != '\0')
                            {
                                ss << currentLetter->data;
                            }
                            currentLetter = currentLetter->right;
                        }
                        
                        // Добавляем пробел между словами (кроме последнего)
                        if (currentWord->right != nullptr)
                            ss << " ";
                    }
                    currentWord = currentWord->right;
                }
                
                // Добавляем перенос строки между параграфами (кроме последнего)
                if (currentParagraph->right != nullptr)
                    ss << "\n";
            }
            currentParagraph = currentParagraph->right;
        }
    }
    else
    {
        // Для отладки - показываем уровень и данные
        switch (level)
        {
            case TEXT:
                ss << "TEXT: ";
                break;
            case PARAGRAPH:
                ss << "PARAGRAPH: ";
                break;
            case WORD:
                ss << "WORD: ";
                break;
            case LETTER:
                ss << "LETTER: ";
                break;
            case UNDEFINED:
                ss << "UNDEFINED: ";
                break;
        }
        
        if (data != '\0')
            ss << data;
        
        string props = properties.ToString();
        if (!props.empty())
            ss << " [" << props << "]";
    }
    
    return ss.str();
}

TText* TText::Clone()
{
    return new TText(*this);
}

TText* TText::GetLeft()
{
    return left;
}

TText* TText::GetRight()
{
    return right;
}

TText* TText::GetDown()
{
    return down;
}

TText* TText::GetParent()
{
    return parent;
}

TTextProperties& TText::GetProperties()
{
    return properties;
}

void TText::SetProperties(const TTextProperties& prop)
{
    properties = prop;
}

TText& TText::Find(string prop)
{
    // Простой поиск по строковому представлению свойств
    if (properties.ToString().find(prop) != string::npos)
        return *this;
    
    // Поиск в дочерних элементах
    if (down != nullptr)
    {
        try
        {
            return down->Find(prop);
        }
        catch (...)
        {
            // Продолжаем поиск
        }
    }
    
    // Поиск в соседних элементах
    if (right != nullptr)
    {
        try
        {
            return right->Find(prop);
        }
        catch (...)
        {
            // Продолжаем поиск
        }
    }
    
    // Если не найдено, возвращаем текущий элемент
    return *this;
}

void TText::SetLeft(TText* p)
{
    left = p;
    if (p != nullptr)
        p->parent = this;
}

void TText::SetRight(TText* p)
{
    right = p;
    if (p != nullptr)
        p->parent = this;
}

void TText::SetDown(TText* p)
{
    down = p;
    if (p != nullptr)
        p->parent = this;
}

void TText::SetParent(TText* p)
{
    parent = p;
}

ELevel TText::GetLevel()
{
    return level;
}

char TText::GetData()
{
    return data;
}

void TText::SetData(char _data)
{
    data = _data;
}

void TText::SetLevel(ELevel _level)
{
    level = _level;
}