# Реализация хранения данных с помощью TText

## Обзор

Класс [`TTextStorage`](TTextStorage.h) предоставляет эффективный способ хранения и управления текстовыми данными с использованием иерархической структуры [`TText`](../structures/TText.h). Это решение обеспечивает:

- **Прямое хранение в TText**: данные хранятся непосредственно в структуре TText
- **Эффективную синхронизацию**: автоматическая синхронизация с Qt интерфейсом
- **Гранулярное форматирование**: форматирование на уровне символов, слов и абзацев
- **Оптимизированные операции**: быстрые вставка, удаление и поиск

## Архитектура TTextStorage

### Основные компоненты

```cpp
class TTextStorage {
private:
    std::unique_ptr<TText> m_document;  // Корневой документ (TEXT уровень)
    mutable QString m_cachedText;       // Кэшированное строковое представление
    mutable bool m_textCacheValid;      // Флаг валидности кэша
};
```

### Иерархическая структура данных

```
TTextStorage
└── m_document (TEXT)
    └── Paragraph 1 (PARAGRAPH)
        ├── Word 1 (WORD)
        │   ├── Letter 'П' (LETTER)
        │   ├── Letter 'р' (LETTER)
        │   └── Letter 'и' (LETTER)
        ├── Word 2 (WORD)
        │   ├── Letter 'в' (LETTER)
        │   ├── Letter 'е' (LETTER)
        │   └── Letter 'т' (LETTER)
        └── ...
    └── Paragraph 2 (PARAGRAPH)
        └── ...
```

## Основные возможности

### 1. Базовые операции с текстом

```cpp
TTextStorage storage;

// Установка текста
storage.setText("Привет мир!\nВторой абзац.");

// Получение текста
QString text = storage.getText();

// Очистка
storage.clear();

// Проверка на пустоту
bool empty = storage.isEmpty();
```

### 2. Операции редактирования

```cpp
// Вставка текста
storage.insertText(7, "красивый ");

// Удаление текста
storage.deleteText(0, 7);

// Замена текста
storage.replaceText(0, 5, "Новый");
```

### 3. Работа с форматированием

```cpp
// Создание свойств форматирования
TTextProperties boldProps;
boldProps.SetProperty(ETextFlags::Bold);

TTextProperties italicProps;
italicProps.SetProperty(ETextFlags::Italic);

// Форматирование символов
storage.setCharacterFormat(0, 5, boldProps);

// Форматирование слов
storage.setWordFormat(0, italicProps);

// Форматирование абзацев
storage.setParagraphFormat(0, boldProps);

// Получение форматирования
TTextProperties props = storage.getCharacterFormat(0);
```

### 4. Навигация и поиск

```cpp
// Получение количества элементов
int charCount = storage.getCharacterCount();
int wordCount = storage.getWordCount();
int paragraphCount = storage.getParagraphCount();

// Поиск текста
int position = storage.findText("мир");

// Получение элементов структуры
TText* character = storage.getCharacterAt(5);
TText* word = storage.getWordAt(5);
TText* paragraph = storage.getParagraphAt(5);
```

### 5. Файловые операции

```cpp
// Сохранение в файл
storage.saveToFile("document.txt");

// Загрузка из файла
storage.loadFromFile("document.txt");
```

## Интеграция с TextEditorWidget

### Обновленная архитектура

```cpp
class TextEditorWidget : public QTextEdit {
private:
    TText* m_textData;          // Для обратной совместимости
    TTextStorage m_storage;     // Основное хранилище данных
    bool m_updating;
    
public:
    // Новые методы для работы с TTextStorage
    void setTextContent(const QString& text);
    QString getTextContent() const;
    TTextStorage* getStorage() { return &m_storage; }
};
```

### Синхронизация данных

```cpp
void TextEditorWidget::onTextChanged() {
    if (!m_updating) {
        // Синхронизируем с TTextStorage
        m_storage.setText(toPlainText());
        
        // Обновляем TText для обратной совместимости
        updateTTextFromEditor();
        
        emit textModified();
    }
}
```

## Преимущества новой реализации

### 1. **Эффективное хранение**
- Данные хранятся непосредственно в структуре TText
- Кэширование строкового представления для быстрого доступа
- Умное управление памятью через `std::unique_ptr`

### 2. **Гранулярное форматирование**
```cpp
// Можно форматировать отдельные символы
storage.setCharacterFormat(0, 1, boldProps);

// Целые слова
storage.setWordFormat(0, italicProps);

// Или абзацы
storage.setParagraphFormat(0, underlineProps);
```

### 3. **Структурированный доступ**
```cpp
// Прямой доступ к элементам иерархии
TText* document = storage.getRootDocument();
TText* firstParagraph = document->GetDown();
TText* firstWord = firstParagraph->GetDown();
TText* firstLetter = firstWord->GetDown();
```

### 4. **Оптимизированные операции**
- Быстрая навигация по структуре через указатели
- Эффективные операции вставки/удаления
- Кэширование для частых операций чтения

## Пример использования

```cpp
#include "TTextStorage.h"

void demonstrateStorage() {
    TTextStorage storage;
    
    // 1. Создание структурированного текста
    storage.setText("Заголовок\nОбычный текст с выделением.");
    
    // 2. Применение форматирования
    TTextProperties headerProps;
    headerProps.SetProperty(ETextFlags::Bold);
    storage.setParagraphFormat(0, headerProps);  // Заголовок жирным
    
    TTextProperties emphasisProps;
    emphasisProps.SetProperty(ETextFlags::Italic);
    storage.setCharacterFormat(25, 10, emphasisProps);  // "выделением" курсивом
    
    // 3. Навигация по структуре
    qDebug() << "Документ содержит:" << storage.getParagraphCount() << "абзацев";
    qDebug() << "Всего слов:" << storage.getWordCount();
    
    // 4. Работа с элементами
    TText* firstChar = storage.getCharacterAt(0);
    if (firstChar && firstChar->GetProperties().HasProperty(ETextFlags::Bold)) {
        qDebug() << "Первый символ выделен жирным";
    }
    
    // 5. Сохранение результата
    storage.saveToFile("formatted_document.txt");
}
```

## Отладка и диагностика

```cpp
// Вывод структуры в консоль
storage.printStructure();

// Проверка целостности
bool valid = storage.validateStructure();

// Получение статистики
qDebug() << "Символов:" << storage.getCharacterCount();
qDebug() << "Слов:" << storage.getWordCount();
qDebug() << "Абзацев:" << storage.getParagraphCount();
```

## Производительность

### Оптимизации
- **Ленивое кэширование**: строковое представление обновляется только при необходимости
- **Умные указатели**: автоматическое управление памятью
- **Прямая навигация**: быстрый доступ через указатели TText

### Рекомендации
- Используйте `setTextContent()` для больших изменений
- Применяйте форматирование блоками для лучшей производительности
- Кэш автоматически инвалидируется при изменениях

## Заключение

Реализация хранения через `TTextStorage` обеспечивает:

✅ **Полное использование возможностей TText**  
✅ **Эффективное управление памятью**  
✅ **Гранулярное форматирование**  
✅ **Простую интеграцию с Qt**  
✅ **Высокую производительность**  

Эта архитектура идеально подходит для текстовых редакторов, где важны как структурированность данных, так и производительность операций редактирования.