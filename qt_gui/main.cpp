#include <QApplication>
#include <QStyleFactory>
#include <QDir>
#include <QStandardPaths>
#include <QMessageBox>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Настройка приложения
    app.setApplicationName("Text Editor");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("TText Project");
    app.setApplicationDisplayName("Текстовый редактор на основе TText");
    
    // Установка стиля приложения
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Настройка темы (опционально)
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(25, 25, 25));
    darkPalette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    
    // Раскомментируйте следующую строку для темной темы
    // app.setPalette(darkPalette);
    
    try {
        // Создание и показ главного окна
        MainWindow window;
        window.show();
        
        // Запуск цикла событий
        return app.exec();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(nullptr, "Критическая ошибка", 
            QString("Произошла ошибка при запуске приложения:\n%1").arg(e.what()));
        return -1;
    }
    catch (...) {
        QMessageBox::critical(nullptr, "Критическая ошибка", 
            "Произошла неизвестная ошибка при запуске приложения");
        return -1;
    }
}