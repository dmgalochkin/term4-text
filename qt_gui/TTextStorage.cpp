#include "TTextStorage.h"
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QDebug>
#include <algorithm>

TTextStorage::TTextStorage()
    : m_document(new TText(TEXT))
    , m_textCacheValid(false)
{
}

TTextStorage::~TTextStorage()
{
    delete m_document;
}

void TTextStorage::setText(const QString& text)
{
    // Очищаем существующую структуру
    delete m_document;
    m_document = new TText(TEXT);
    
    if (!text.isEmpty()) {
        buildStructureFromText(text);
    }
    
    invalidateCache();
}

QString TTextStorage::getText() const
{
    if (!m_textCacheValid) {
        updateCache();
    }
    return m_cachedText;
}

void TTextStorage::clear()
{
    delete m_document;
    m_document = new TText(TEXT);
    invalidateCache();
}

bool TTextStorage::isEmpty() const
{
    return m_document->GetDown() == nullptr;
}

void TTextStorage::insertText(int position, const QString& text)
{
    if (text.isEmpty()) return;
    
    // Получаем текущий текст
    QString currentText = getText();
    
    // Вставляем новый текст
    currentText.insert(position, text);
    
    // Перестраиваем структуру
    setText(currentText);
}

void TTextStorage::deleteText(int position, int length)
{
    if (length <= 0) return;
    
    // Получаем текущий текст
    QString currentText = getText();
    
    // Удаляем текст
    currentText.remove(position, length);
    
    // Перестраиваем структуру
    setText(currentText);
}

void TTextStorage::replaceText(int position, int length, const QString& newText)
{
    // Получаем текущий текст
    QString currentText = getText();
    
    // Заменяем текст
    currentText.replace(position, length, newText);
    
    // Перестраиваем структуру
    setText(currentText);
}

void TTextStorage::setCharacterFormat(int position, int length, const TTextProperties& properties)
{
    for (int i = 0; i < length; ++i) {
        TText* character = getCharacterAt(position + i);
        if (character) {
            character->SetProperties(properties);
        }
    }
    invalidateCache();
}

TTextProperties TTextStorage::getCharacterFormat(int position) const
{
    TText* character = getCharacterAt(position);
    if (character) {
        return character->GetProperties();
    }
    return TTextProperties();
}

void TTextStorage::setWordFormat(int wordIndex, const TTextProperties& properties)
{
    TText* word = findWordByIndex(wordIndex);
    if (word) {
        // Применяем форматирование ко всем символам в слове
        TText* letter = word->GetDown();
        while (letter) {
            letter->SetProperties(properties);
            letter = letter->GetRight();
        }
    }
    invalidateCache();
}

void TTextStorage::setParagraphFormat(int paragraphIndex, const TTextProperties& properties)
{
    TText* paragraph = findParagraphByIndex(paragraphIndex);
    if (paragraph) {
        // Применяем форматирование ко всем словам в абзаце
        TText* word = paragraph->GetDown();
        while (word) {
            TText* letter = word->GetDown();
            while (letter) {
                letter->SetProperties(properties);
                letter = letter->GetRight();
            }
            word = word->GetRight();
        }
    }
    invalidateCache();
}

int TTextStorage::getCharacterCount() const
{
    return countElements(m_document, LETTER);
}

int TTextStorage::getWordCount() const
{
    return countElements(m_document, WORD);
}

int TTextStorage::getParagraphCount() const
{
    return countElements(m_document, PARAGRAPH);
}

int TTextStorage::findText(const QString& searchText, int startPosition) const
{
    QString text = getText();
    return text.indexOf(searchText, startPosition);
}

TText* TTextStorage::getCharacterAt(int position) const
{
    return findCharacterByPosition(position);
}

TText* TTextStorage::getWordAt(int position) const
{
    TText* character = getCharacterAt(position);
    if (character) {
        // Поднимаемся до уровня слова
        TText* parent = character->GetParent();
        while (parent && parent->GetLevel() != WORD) {
            parent = parent->GetParent();
        }
        return parent;
    }
    return nullptr;
}

TText* TTextStorage::getParagraphAt(int position) const
{
    TText* character = getCharacterAt(position);
    if (character) {
        // Поднимаемся до уровня абзаца
        TText* parent = character->GetParent();
        while (parent && parent->GetLevel() != PARAGRAPH) {
            parent = parent->GetParent();
        }
        return parent;
    }
    return nullptr;
}

bool TTextStorage::loadFromFile(const QString& fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream in(&file);
    QString content = in.readAll();
    setText(content);
    
    return true;
}

bool TTextStorage::saveToFile(const QString& fileName) const
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream out(&file);
    out << getText();
    
    return true;
}

void TTextStorage::buildStructureFromText(const QString& text)
{
    if (text.isEmpty()) return;
    
    // Разбиваем текст на абзацы
    QStringList paragraphs = text.split('\n');
    
    TText* prevParagraph = nullptr;
    
    for (const QString& paragraphText : paragraphs) {
        if (paragraphText.isEmpty()) {
            // Пустой абзац
            TText* paragraph = new TText(PARAGRAPH);
            
            if (prevParagraph) {
                linkSiblings(prevParagraph, paragraph);
            } else {
                linkElements(m_document, paragraph);
            }
            prevParagraph = paragraph;
            continue;
        }
        
        TText* paragraph = createParagraph(paragraphText);
        
        if (prevParagraph) {
            linkSiblings(prevParagraph, paragraph);
        } else {
            linkElements(m_document, paragraph);
        }
        prevParagraph = paragraph;
    }
}

TText* TTextStorage::createParagraph(const QString& paragraphText)
{
    TText* paragraph = new TText(PARAGRAPH);
    
    // Разбиваем абзац на слова
    QStringList words = paragraphText.split(' ', Qt::SkipEmptyParts);
    
    TText* prevWord = nullptr;
    
    for (const QString& wordText : words) {
        TText* word = createWord(wordText);
        
        if (prevWord) {
            linkSiblings(prevWord, word);
        } else {
            linkElements(paragraph, word);
        }
        prevWord = word;
    }
    
    return paragraph;
}

TText* TTextStorage::createWord(const QString& wordText)
{
    TText* word = new TText(WORD);
    
    TText* prevLetter = nullptr;
    
    for (const QChar& ch : wordText) {
        TText* letter = createLetter(ch);
        
        if (prevLetter) {
            linkSiblings(prevLetter, letter);
        } else {
            linkElements(word, letter);
        }
        prevLetter = letter;
    }
    
    return word;
}

TText* TTextStorage::createLetter(QChar character)
{
    TText* letter = new TText(character.toLatin1());
    return letter;
}

void TTextStorage::linkElements(TText* parent, TText* child)
{
    parent->SetDown(child);
    child->SetParent(parent);
}

void TTextStorage::linkSiblings(TText* left, TText* right)
{
    left->SetRight(right);
    right->SetLeft(left);
    
    // Устанавливаем общего родителя
    if (left->GetParent()) {
        right->SetParent(left->GetParent());
    }
}

TText* TTextStorage::findCharacterByPosition(int position) const
{
    int currentPos = 0;
    
    // Проходим по всем абзацам
    TText* paragraph = m_document->GetDown();
    while (paragraph) {
        // Проходим по всем словам в абзаце
        TText* word = paragraph->GetDown();
        while (word) {
            // Проходим по всем символам в слове
            TText* letter = word->GetDown();
            while (letter) {
                if (currentPos == position) {
                    return letter;
                }
                currentPos++;
                letter = letter->GetRight();
            }
            
            // Добавляем пробел между словами
            if (word->GetRight()) {
                if (currentPos == position) {
                    // Возвращаем пробел как специальный символ
                    return nullptr; // Можно создать специальный объект для пробела
                }
                currentPos++;
            }
            
            word = word->GetRight();
        }
        
        // Добавляем символ новой строки между абзацами
        if (paragraph->GetRight()) {
            if (currentPos == position) {
                return nullptr; // Можно создать специальный объект для новой строки
            }
            currentPos++;
        }
        
        paragraph = paragraph->GetRight();
    }
    
    return nullptr;
}

TText* TTextStorage::findWordByIndex(int wordIndex) const
{
    int currentIndex = 0;
    
    TText* paragraph = m_document->GetDown();
    while (paragraph) {
        TText* word = paragraph->GetDown();
        while (word) {
            if (currentIndex == wordIndex) {
                return word;
            }
            currentIndex++;
            word = word->GetRight();
        }
        paragraph = paragraph->GetRight();
    }
    
    return nullptr;
}

TText* TTextStorage::findParagraphByIndex(int paragraphIndex) const
{
    int currentIndex = 0;
    
    TText* paragraph = m_document->GetDown();
    while (paragraph) {
        if (currentIndex == paragraphIndex) {
            return paragraph;
        }
        currentIndex++;
        paragraph = paragraph->GetRight();
    }
    
    return nullptr;
}

void TTextStorage::invalidateCache()
{
    m_textCacheValid = false;
}

void TTextStorage::updateCache() const
{
    m_cachedText.clear();
    
    TText* paragraph = m_document->GetDown();
    while (paragraph) {
        // Извлекаем текст абзаца
        TText* word = paragraph->GetDown();
        while (word) {
            TText* letter = word->GetDown();
            while (letter) {
                m_cachedText += QChar(letter->GetData());
                letter = letter->GetRight();
            }
            
            // Добавляем пробел между словами
            if (word->GetRight()) {
                m_cachedText += ' ';
            }
            
            word = word->GetRight();
        }
        
        // Добавляем новую строку между абзацами
        if (paragraph->GetRight()) {
            m_cachedText += '\n';
        }
        
        paragraph = paragraph->GetRight();
    }
    
    m_textCacheValid = true;
}

int TTextStorage::countElements(TText* root, ELevel level) const
{
    if (!root) return 0;
    
    int count = 0;
    
    if (root->GetLevel() == level) {
        count = 1;
    }
    
    // Рекурсивно считаем дочерние элементы
    TText* child = root->GetDown();
    while (child) {
        count += countElements(child, level);
        child = child->GetRight();
    }
    
    return count;
}

void TTextStorage::printStructure() const
{
    qDebug() << "=== TText Structure ===";
    qDebug() << "Document:";
    
    TText* paragraph = m_document->GetDown();
    int paragraphIndex = 0;
    
    while (paragraph) {
        qDebug() << "  Paragraph" << paragraphIndex << ":";
        
        TText* word = paragraph->GetDown();
        int wordIndex = 0;
        
        while (word) {
            QString wordText;
            TText* letter = word->GetDown();
            while (letter) {
                wordText += QChar(letter->GetData());
                letter = letter->GetRight();
            }
            
            qDebug() << "    Word" << wordIndex << ":" << wordText;
            wordIndex++;
            word = word->GetRight();
        }
        
        paragraphIndex++;
        paragraph = paragraph->GetRight();
    }
    
    qDebug() << "======================";
}

bool TTextStorage::validateStructure() const
{
    // Проверяем целостность структуры
    // Это упрощенная версия, можно расширить
    
    TText* paragraph = m_document->GetDown();
    while (paragraph) {
        if (paragraph->GetLevel() != PARAGRAPH) {
            qDebug() << "Invalid paragraph level";
            return false;
        }
        
        TText* word = paragraph->GetDown();
        while (word) {
            if (word->GetLevel() != WORD) {
                qDebug() << "Invalid word level";
                return false;
            }
            
            TText* letter = word->GetDown();
            while (letter) {
                if (letter->GetLevel() != LETTER) {
                    qDebug() << "Invalid letter level";
                    return false;
                }
                letter = letter->GetRight();
            }
            
            word = word->GetRight();
        }
        
        paragraph = paragraph->GetRight();
    }
    
    return true;
}