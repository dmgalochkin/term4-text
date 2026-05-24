#ifndef TTEXTSTORAGE_H
#define TTEXTSTORAGE_H

#include "TText.h"
#include "TTextProperties.h"
#include <QString>
#include <QTextCharFormat>
#include <QTextCursor>
#include <vector>

/**
 * @brief Класс для эффективного управления хранением данных через TText
 * 
 * Обеспечивает:
 * - Прямое хранение данных в структуре TText
 * - Эффективную синхронизацию с Qt
 * - Управление форматированием на уровне символов/слов/абзацев
 * - Оптимизированные операции вставки/удаления
 */
class TTextStorage
{
public:
    TTextStorage();
    ~TTextStorage();

    // Основные операции с данными
    void setText(const QString& text);
    QString getText() const;
    void clear();
    bool isEmpty() const;
    
    // Операции редактирования
    void insertText(int position, const QString& text);
    void deleteText(int position, int length);
    void replaceText(int position, int length, const QString& newText);
    
    // Работа с форматированием
    void setCharacterFormat(int position, int length, const TTextProperties& properties);
    TTextProperties getCharacterFormat(int position) const;
    void setWordFormat(int wordIndex, const TTextProperties& properties);
    void setParagraphFormat(int paragraphIndex, const TTextProperties& properties);
    
    // Навигация по структуре
    int getCharacterCount() const;
    int getWordCount() const;
    int getParagraphCount() const;
    
    // Поиск и навигация
    int findText(const QString& searchText, int startPosition = 0) const;
    int getWordStart(int position) const;
    int getWordEnd(int position) const;
    int getParagraphStart(int position) const;
    int getParagraphEnd(int position) const;
    
    // Получение элементов структуры
    TText* getCharacterAt(int position) const;
    TText* getWordAt(int position) const;
    TText* getParagraphAt(int position) const;
    TText* getRootDocument() const { return m_document; }
    
    // Преобразование позиций
    struct TextPosition {
        int paragraph;
        int word;
        int character;
    };
    TextPosition getStructuredPosition(int linearPosition) const;
    int getLinearPosition(const TextPosition& structuredPos) const;
    
    // Операции с файлами
    bool loadFromFile(const QString& fileName);
    bool saveToFile(const QString& fileName) const;
    
    // Отладка и диагностика
    void printStructure() const;
    bool validateStructure() const;

private:
    TText* m_document;                  // Корневой документ
    mutable QString m_cachedText;       // Кэшированное строковое представление
    mutable bool m_textCacheValid;      // Флаг валидности кэша
    
    // Внутренние методы построения структуры
    void buildStructureFromText(const QString& text);
    TText* createParagraph(const QString& paragraphText);
    TText* createWord(const QString& wordText);
    TText* createLetter(QChar character);
    
    // Методы навигации по структуре
    TText* findCharacterByPosition(int position) const;
    TText* findWordByIndex(int wordIndex) const;
    TText* findParagraphByIndex(int paragraphIndex) const;
    
    // Методы обновления кэша
    void invalidateCache();
    void updateCache() const;
    
    // Вспомогательные методы
    void linkElements(TText* parent, TText* child);
    void linkSiblings(TText* left, TText* right);
    int countElements(TText* root, ELevel level) const;
    QString extractText(TText* element) const;
    
    // Методы для операций редактирования
    void insertIntoStructure(int position, const QString& text);
    void deleteFromStructure(int position, int length);
    void rebuildStructureAfterEdit();
};

#endif // TTEXTSTORAGE_H