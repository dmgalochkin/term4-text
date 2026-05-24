# Исправление проблемы с потерей форматирования при выделении текста

## Проблема

При выделении текста в Qt редакторе форматирование "слетало" из-за того, что:

1. Qt редактор перестраивал текст при изменениях
2. Синхронизация с [`TTextStorage`](TTextStorage.h) не сохраняла форматирование
3. Методы форматирования не учитывали выделенный текст

## Решение

### 1. Улучшенная синхронизация форматирования

Добавлены новые методы в [`TextEditorWidget`](TextEditorWidget.h):

```cpp
// Сохранение форматирования при обновлениях
void preserveFormattingDuringUpdate();
void restoreFormattingFromTTextStorage();
```

### 2. Обновленный метод onTextChanged

```cpp
void TextEditorWidget::onTextChanged()
{
    if (!m_updating) {
        // Сохраняем форматирование перед обновлением
        preserveFormattingDuringUpdate();
        
        // Синхронизируем с TTextStorage
        m_storage.setText(toPlainText());
        
        // Обновляем TText для обратной совместимости
        updateTTextFromEditor();
        
        emit textModified();
    }
}
```

### 3. Улучшенные методы форматирования

Теперь методы `setBold()`, `setItalic()`, `setUnderline()`, `setStrikethrough()` правильно обрабатывают выделенный текст:

```cpp
void TextEditorWidget::setBold(bool bold)
{
    QTextCursor cursor = textCursor();
    int start = cursor.selectionStart();
    int length = cursor.selectionEnd() - start;
    
    if (length == 0) {
        // Если нет выделения, применяем к текущему символу
        QTextCharFormat format;
        format.setFontWeight(bold ? QFont::Bold : QFont::Normal);
        mergeCurrentCharFormat(format);
    } else {
        // Применяем к выделенному тексту
        TTextProperties props;
        if (bold) {
            props.SetProperty(ETextFlags::Bold);
        } else {
            props.UnsetProperty(ETextFlags::Bold);
        }
        
        // Обновляем форматирование в TTextStorage
        m_storage.setCharacterFormat(start, length, props);
        
        // Применяем в Qt редакторе
        QTextCharFormat format;
        format.setFontWeight(bold ? QFont::Bold : QFont::Normal);
        cursor.mergeCharFormat(format);
    }
    
    emit formatChanged();
}
```

## Ключевые улучшения

### 1. Двойная синхронизация
- **Qt → TTextStorage**: форматирование сохраняется в структуре TText
- **TTextStorage → Qt**: форматирование восстанавливается в редакторе

### 2. Обработка выделенного текста
- Определяется начало и длина выделения
- Форматирование применяется ко всему выделенному диапазону
- Синхронизация происходит как в TTextStorage, так и в Qt

### 3. Сохранение форматирования при изменениях

```cpp
void TextEditorWidget::preserveFormattingDuringUpdate()
{
    if (m_updating) return;
    
    // Сохраняем форматирование из Qt в TTextStorage перед обновлением текста
    QString currentText = toPlainText();
    
    // Проходим по всем символам и сохраняем их форматирование
    for (int i = 0; i < currentText.length(); ++i) {
        TTextProperties props = getFormattingAtPosition(i);
        
        // Получаем символ из TTextStorage и обновляем его свойства
        TText* character = m_storage.getCharacterAt(i);
        if (character) {
            character->SetProperties(props);
        }
    }
}
```

### 4. Восстановление форматирования

```cpp
void TextEditorWidget::restoreFormattingFromTTextStorage()
{
    if (m_updating) return;
    
    m_updating = true;
    
    // Восстанавливаем форматирование из TTextStorage в Qt редактор
    QString text = toPlainText();
    
    QTextCursor cursor = textCursor();
    cursor.beginEditBlock();
    
    for (int i = 0; i < text.length(); ++i) {
        TText* character = m_storage.getCharacterAt(i);
        if (character) {
            TTextProperties props = character->GetProperties();
            
            // Применяем форматирование к символу в Qt редакторе
            cursor.setPosition(i);
            cursor.setPosition(i + 1, QTextCursor::KeepAnchor);
            
            QTextCharFormat format;
            applyTTextPropertiesToFormat(props, format);
            cursor.mergeCharFormat(format);
        }
    }
    
    cursor.endEditBlock();
    m_updating = false;
}
```

## Результат

После внесения этих изменений:

✅ **Форматирование сохраняется** при выделении текста  
✅ **Синхронизация работает** в обе стороны (Qt ↔ TTextStorage)  
✅ **Выделенный текст** корректно форматируется  
✅ **Структура TText** содержит актуальное форматирование  
✅ **Производительность** остается высокой благодаря флагу m_updating  

## Использование

Теперь пользователь может:

1. **Выделить текст** любой длины
2. **Применить форматирование** (жирный, курсив, подчеркивание, зачеркивание)
3. **Форматирование сохранится** в структуре TText
4. **При сохранении/загрузке** форматирование не потеряется

## Дополнительные возможности

Система также поддерживает:

- **Смешанное форматирование**: разные символы могут иметь разные свойства
- **Иерархическое форматирование**: через методы `setWordFormat()` и `setParagraphFormat()`
- **Программное форматирование**: через прямое обращение к TTextStorage

Эти исправления обеспечивают надежную работу с форматированием текста в Qt редакторе на основе структуры TText.