# Интеграция класса TText с Qt интерфейсом

## Обзор класса TText

Класс [`TText`](../structures/TText.h) представляет иерархическую структуру данных для работы с текстом. Он организует текст в виде дерева с четырьмя уровнями:

```cpp
enum ELevel
{
    TEXT = 0,        // Весь документ
    PARAGRAPH = 1,   // Абзац
    WORD = 2,        // Слово  
    LETTER = 3,      // Символ
    UNDEFINED = 4    // Неопределенный уровень
};
```

### Структура TText

```cpp
class TText
{
protected:
    ELevel level;           // Уровень элемента
    char data;             // Данные (символ)
    TText* left;           // Левый соседний элемент
    TText* right;          // Правый соседний элемент  
    TText* down;           // Дочерний элемент
    TText* parent;         // Родительский элемент
    TTextProperties properties; // Свойства форматирования
};
```

## Как TText используется в Qt редакторе

### 1. Создание и инициализация

В [`TextEditorWidget`](TextEditorWidget.cpp) TText создается при инициализации:

```cpp
TextEditorWidget::TextEditorWidget(QWidget *parent)
    : QTextEdit(parent), m_textData(nullptr), m_updating(false)
{
    // Создаем пустой TText объект
    m_textData = new TText(TEXT);
}
```

### 2. Преобразование между Qt и TText

#### Из строки в TText:
```cpp
TText* TextEditorWidget::stringToTText(const QString& str)
{
    return TText::FromString(str.toStdString());
}
```

#### Из TText в строку:
```cpp
QString TextEditorWidget::tTextToString(TText* text)
{
    if (!text) return QString();
    return QString::fromStdString(text->ToString());
}
```

### 3. Синхронизация данных

При изменении текста в Qt редакторе автоматически обновляется структура TText:

```cpp
void TextEditorWidget::updateTTextFromEditor()
{
    if (m_updating) return;
    
    QString content = toPlainText();
    
    if (m_textData) {
        delete m_textData;
    }
    
    m_textData = stringToTText(content);
}
```

### 4. Работа с форматированием

Свойства форматирования из [`TTextProperties`](../structures/TTextProperties.h) преобразуются в Qt форматы:

```cpp
void TextEditorWidget::applyTTextPropertiesToFormat(
    const TTextProperties& properties, 
    QTextCharFormat& format)
{
    format.setFontWeight(properties.HasProperty(ETextFlags::Bold) ? 
                        QFont::Bold : QFont::Normal);
    format.setFontItalic(properties.HasProperty(ETextFlags::Italic));
    format.setFontUnderline(properties.HasProperty(ETextFlags::Underline));
    format.setFontStrikeOut(properties.HasProperty(ETextFlags::Strikethrough));
}
```

### 5. Сохранение и загрузка файлов

При сохранении используется метод `ToString()` класса TText:

```cpp
bool TextEditorWidget::saveToFile(const QString& fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream out(&file);
    updateTTextFromEditor();
    
    if (m_textData) {
        out << QString::fromStdString(m_textData->ToString());
    }
    
    return true;
}
```

При загрузке используется статический метод `FromString()`:

```cpp
bool TextEditorWidget::loadFromFile(const QString& fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream in(&file);
    QString content = in.readAll();
    
    // Создаем TText из строки
    TText* newText = TText::FromString(content.toStdString());
    setTextFromTText(newText);
    delete newText;
    
    return true;
}
```

## Ключевые методы TText

### Статические методы
- `TText::FromString(const string& text)` - создает структуру TText из строки
- `ToString()` - преобразует структуру TText в строку

### Навигационные методы
- `GetLeft()`, `GetRight()` - горизонтальная навигация
- `GetDown()`, `GetParent()` - вертикальная навигация
- `SetLeft()`, `SetRight()`, `SetDown()`, `SetParent()` - установка связей

### Работа с данными
- `GetData()`, `SetData()` - получение/установка символа
- `GetLevel()`, `SetLevel()` - получение/установка уровня
- `Clone()` - создание копии

### Работа со свойствами
- `GetProperties()` - получение свойств форматирования
- `SetProperties()` - установка свойств форматирования

## Преимущества интеграции

1. **Иерархическая структура**: TText позволяет работать с текстом на разных уровнях (документ → абзац → слово → символ)

2. **Встроенное форматирование**: каждый элемент может иметь свои свойства форматирования через TTextProperties

3. **Эффективная навигация**: система указателей позволяет быстро перемещаться по структуре

4. **Гибкость**: можно легко добавлять новые свойства и функциональность

## Пример использования

```cpp
// Создание текста из строки
TText* text = TText::FromString("Привет мир!");

// Получение строкового представления
string result = text->ToString();

// Работа со свойствами
TTextProperties props;
props.SetProperty(ETextFlags::Bold);
text->SetProperties(props);

// Навигация по структуре
TText* firstParagraph = text->GetDown();
TText* firstWord = firstParagraph->GetDown();
TText* firstLetter = firstWord->GetDown();
```

Эта интеграция обеспечивает мощный и гибкий способ работы с текстом, сочетая удобство Qt интерфейса с продвинутыми возможностями структуры данных TText.