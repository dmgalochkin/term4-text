#include "TTextStorage.h"
#include <QDebug>
#include <QCoreApplication>

/**
 * @brief Демонстрация использования TTextStorage для хранения данных через TText
 */
void demonstrateTTextStorage()
{
    qDebug() << "=== Демонстрация TTextStorage ===";
    
    // Создаем хранилище
    TTextStorage storage;
    
    // 1. Базовые операции с текстом
    qDebug() << "\n1. Базовые операции:";
    storage.setText("Привет мир!\nЭто второй абзац.");
    qDebug() << "Установлен текст:" << storage.getText();
    qDebug() << "Количество символов:" << storage.getCharacterCount();
    qDebug() << "Количество слов:" << storage.getWordCount();
    qDebug() << "Количество абзацев:" << storage.getParagraphCount();
    
    // 2. Структура данных
    qDebug() << "\n2. Структура TText:";
    storage.printStructure();
    
    // 3. Операции редактирования
    qDebug() << "\n3. Операции редактирования:";
    storage.insertText(7, "красивый ");
    qDebug() << "После вставки 'красивый ':" << storage.getText();
    
    storage.deleteText(0, 7); // Удаляем "Привет "
    qDebug() << "После удаления 'Привет ':" << storage.getText();
    
    storage.replaceText(0, 8, "Прекрасный");
    qDebug() << "После замены на 'Прекрасный':" << storage.getText();
    
    // 4. Работа с форматированием
    qDebug() << "\n4. Форматирование:";
    
    // Создаем свойства форматирования
    TTextProperties boldProps;
    boldProps.SetProperty(ETextFlags::Bold);
    
    TTextProperties italicProps;
    italicProps.SetProperty(ETextFlags::Italic);
    
    // Применяем форматирование к первому слову
    storage.setWordFormat(0, boldProps);
    qDebug() << "Применено жирное форматирование к первому слову";
    
    // Применяем форматирование к символам
    storage.setCharacterFormat(5, 3, italicProps);
    qDebug() << "Применено курсивное форматирование к символам 5-7";
    
    // 5. Навигация по структуре
    qDebug() << "\n5. Навигация:";
    
    // Получаем элементы структуры
    TText* firstChar = storage.getCharacterAt(0);
    if (firstChar) {
        qDebug() << "Первый символ:" << QChar(firstChar->GetData());
        qDebug() << "Его свойства - жирный:" << firstChar->GetProperties().HasProperty(ETextFlags::Bold);
    }
    
    TText* firstWord = storage.getWordAt(0);
    if (firstWord) {
        qDebug() << "Первое слово найдено на уровне:" << firstWord->GetLevel();
    }
    
    TText* firstParagraph = storage.getParagraphAt(0);
    if (firstParagraph) {
        qDebug() << "Первый абзац найден на уровне:" << firstParagraph->GetLevel();
    }
    
    // 6. Поиск текста
    qDebug() << "\n6. Поиск:";
    int pos = storage.findText("мир");
    qDebug() << "Слово 'мир' найдено на позиции:" << pos;
    
    // 7. Работа с файлами
    qDebug() << "\n7. Файловые операции:";
    QString testFile = "test_storage.txt";
    
    if (storage.saveToFile(testFile)) {
        qDebug() << "Текст сохранен в файл:" << testFile;
        
        // Создаем новое хранилище и загружаем
        TTextStorage newStorage;
        if (newStorage.loadFromFile(testFile)) {
            qDebug() << "Текст загружен из файла:" << newStorage.getText();
            qDebug() << "Структуры идентичны:" << (storage.getText() == newStorage.getText());
        }
    }
    
    // 8. Валидация структуры
    qDebug() << "\n8. Валидация:";
    qDebug() << "Структура валидна:" << storage.validateStructure();
    
    // 9. Демонстрация иерархической структуры
    qDebug() << "\n9. Иерархическая структура:";
    TText* document = storage.getRootDocument();
    qDebug() << "Корневой документ - уровень:" << document->GetLevel();
    
    // Проходим по иерархии
    TText* paragraph = document->GetDown();
    if (paragraph) {
        qDebug() << "Первый абзац - уровень:" << paragraph->GetLevel();
        
        TText* word = paragraph->GetDown();
        if (word) {
            qDebug() << "Первое слово - уровень:" << word->GetLevel();
            
            TText* letter = word->GetDown();
            if (letter) {
                qDebug() << "Первая буква - уровень:" << letter->GetLevel() 
                         << ", символ:" << QChar(letter->GetData());
            }
        }
    }
    
    qDebug() << "\n=== Демонстрация завершена ===";
}

// Функция для запуска демонстрации как отдельного приложения
int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    
    demonstrateTTextStorage();
    
    return 0;
}