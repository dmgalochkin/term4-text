#include "MainWindow.h"
#include "TextEditorWidget.h"
#include <QApplication>
#include <QCloseEvent>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QFile>
#include <QStandardPaths>

MainWindow::MainWindow(QWidget *parent)
  : QMainWindow(parent)
  , m_textEditor(nullptr)
  , m_statusLabel(nullptr)
  , m_positionLabel(nullptr)
  , m_lengthLabel(nullptr)
  , m_documentModified(false)
{
  setupUI();
  setupMenuBar();
  setupToolBar();
  setupStatusBar();
  setupConnections();
  updateWindowTitle();
  updateStatusBar();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
  m_textEditor = new TextEditorWidget(this);
  setCentralWidget(m_textEditor);
  
  resize(800, 600);
}

void MainWindow::setupMenuBar()
{
  QMenu *fileMenu = menuBar()->addMenu("&Файл");
  
  m_newAction = new QAction("&Новый", this);
  m_newAction->setShortcut(QKeySequence::New);
  m_newAction->setStatusTip("Создать новый документ");
  fileMenu->addAction(m_newAction);
  
  m_openAction = new QAction("&Открыть...", this);
  m_openAction->setShortcut(QKeySequence::Open);
  m_openAction->setStatusTip("Открыть существующий документ");
  fileMenu->addAction(m_openAction);
  
  fileMenu->addSeparator();
  
  m_saveAction = new QAction("&Сохранить", this);
  m_saveAction->setShortcut(QKeySequence::Save);
  m_saveAction->setStatusTip("Сохранить документ");
  fileMenu->addAction(m_saveAction);
  
  m_saveAsAction = new QAction("Сохранить &как...", this);
  m_saveAsAction->setShortcut(QKeySequence::SaveAs);
  m_saveAsAction->setStatusTip("Сохранить документ под новым именем");
  fileMenu->addAction(m_saveAsAction);
  
  fileMenu->addSeparator();
  
  m_exitAction = new QAction("В&ыход", this);
  m_exitAction->setShortcut(QKeySequence::Quit);
  m_exitAction->setStatusTip("Выйти из приложения");
  fileMenu->addAction(m_exitAction);
  
  QMenu *formatMenu = menuBar()->addMenu("&Формат");
  
  m_boldAction = new QAction("&Жирный", this);
  m_boldAction->setShortcut(QKeySequence::Bold);
  m_boldAction->setCheckable(true);
  m_boldAction->setStatusTip("Сделать текст жирным");
  formatMenu->addAction(m_boldAction);
  
  m_italicAction = new QAction("&Курсив", this);
  m_italicAction->setShortcut(QKeySequence::Italic);
  m_italicAction->setCheckable(true);
  m_italicAction->setStatusTip("Сделать текст курсивом");
  formatMenu->addAction(m_italicAction);
  
  m_underlineAction = new QAction("&Подчеркнутый", this);
  m_underlineAction->setShortcut(QKeySequence::Underline);
  m_underlineAction->setCheckable(true);
  m_underlineAction->setStatusTip("Подчеркнуть текст");
  formatMenu->addAction(m_underlineAction);
  
  m_strikethroughAction = new QAction("&Зачеркнутый", this);
  m_strikethroughAction->setCheckable(true);
  m_strikethroughAction->setStatusTip("Зачеркнуть текст");
  formatMenu->addAction(m_strikethroughAction);
  
  QMenu *helpMenu = menuBar()->addMenu("&Справка");
  
  m_helpAction = new QAction("&Помощь", this);
  m_helpAction->setShortcut(QKeySequence::HelpContents);
  m_helpAction->setStatusTip("Показать справку");
  helpMenu->addAction(m_helpAction);
  
  helpMenu->addSeparator();
  
  m_aboutAction = new QAction("&О программе", this);
  m_aboutAction->setStatusTip("Показать информацию о программе");
  helpMenu->addAction(m_aboutAction);
}

void MainWindow::setupToolBar()
{
  QToolBar *toolBar = addToolBar("Основная");
  
  toolBar->addAction(m_newAction);
  toolBar->addAction(m_openAction);
  toolBar->addAction(m_saveAction);
  toolBar->addSeparator();
  
  toolBar->addAction(m_boldAction);
  toolBar->addAction(m_italicAction);
  toolBar->addAction(m_underlineAction);
  toolBar->addAction(m_strikethroughAction);
  toolBar->addSeparator();
}

void MainWindow::setupStatusBar()
{
  m_statusLabel = new QLabel("Готов", this);
  statusBar()->addWidget(m_statusLabel);
  
  statusBar()->addPermanentWidget(new QLabel(" | "));
  
  m_positionLabel = new QLabel("Позиция: 0", this);
  statusBar()->addPermanentWidget(m_positionLabel);
  
  statusBar()->addPermanentWidget(new QLabel(" | "));
  
  m_lengthLabel = new QLabel("Длина: 0", this);
  statusBar()->addPermanentWidget(m_lengthLabel);
}

void MainWindow::setupConnections()
{
  connect(m_newAction, &QAction::triggered, this, &MainWindow::onNewDocument);
  connect(m_openAction, &QAction::triggered, this, &MainWindow::onOpenDocument);
  connect(m_saveAction, &QAction::triggered, this, &MainWindow::onSaveDocument);
  connect(m_saveAsAction, &QAction::triggered, this, &MainWindow::onSaveAsDocument);
  connect(m_exitAction, &QAction::triggered, this, &MainWindow::onExit);
  
  connect(m_boldAction, &QAction::toggled, this, &MainWindow::onBoldToggled);
  connect(m_italicAction, &QAction::toggled, this, &MainWindow::onItalicToggled);
  connect(m_underlineAction, &QAction::toggled, this, &MainWindow::onUnderlineToggled);
  connect(m_strikethroughAction, &QAction::toggled, this, &MainWindow::onStrikethroughToggled);
  
  connect(m_aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
  connect(m_helpAction, &QAction::triggered, this, &MainWindow::onShowHelp);
  
  connect(m_textEditor, &TextEditorWidget::textModified, this, &MainWindow::onTextChanged);
  connect(m_textEditor, &TextEditorWidget::cursorPositionChanged, this, &MainWindow::updateStatusBar);
  connect(m_textEditor, &TextEditorWidget::formatChanged, this, &MainWindow::updateFormatButtons);
}

void MainWindow::onNewDocument()
{
  if (maybeSave()) {
    m_textEditor->clearText();
    setCurrentFile(QString());
    m_documentModified = false;
    updateWindowTitle();
    updateStatusBar();
  }
}

void MainWindow::onOpenDocument()
{
  if (maybeSave()) {
    QString fileName = QFileDialog::getOpenFileName(this,
      "Открыть документ", QString(),
      "Текстовые файлы (*.txt);;Все файлы (*)");
    
    if (!fileName.isEmpty()) {
      if (m_textEditor->loadFromFile(fileName)) {
        setCurrentFile(fileName);
        m_documentModified = false;
        updateWindowTitle();
        updateStatusBar();
        m_statusLabel->setText("Документ загружен");
      } else {
        QMessageBox::warning(this, "Ошибка",
          "Не удалось открыть файл " + fileName);
      }
    }
  }
}

void MainWindow::onSaveDocument()
{
  if (m_currentFileName.isEmpty()) {
    onSaveAsDocument();
  } else {
    if (m_textEditor->saveToFile(m_currentFileName)) {
      m_documentModified = false;
      updateWindowTitle();
      m_statusLabel->setText("Документ сохранен");
    } else {
      QMessageBox::warning(this, "Ошибка",
        "Не удалось сохранить файл " + m_currentFileName);
    }
  }
}

void MainWindow::onSaveAsDocument()
{
  QString fileName = QFileDialog::getSaveFileName(this,
    "Сохранить документ", QString(),
    "Текстовые файлы (*.txt);;Все файлы (*)");
  
  if (!fileName.isEmpty()) {
    if (m_textEditor->saveToFile(fileName)) {
      setCurrentFile(fileName);
      m_documentModified = false;
      updateWindowTitle();
      m_statusLabel->setText("Документ сохранен");
    } else {
      QMessageBox::warning(this, "Ошибка",
        "Не удалось сохранить файл " + fileName);
    }
  }
}

void MainWindow::onExit()
{
  close();
}

void MainWindow::onAbout()
{
  QMessageBox::about(this, "О программе",
    "Текстовый редактор на основе TText\n\n"
    "Версия 1.0\n"
    "Использует структуру данных TText для работы с текстом");
}

void MainWindow::onShowHelp()
{
  QMessageBox::information(this, "Справка",
    "Горячие клавиши:\n\n"
    "Ctrl+N - Новый документ\n"
    "Ctrl+O - Открыть документ\n"
    "Ctrl+S - Сохранить документ\n"
    "Ctrl+Shift+S - Сохранить как...\n"
    "Ctrl+Q - Выход\n\n"
    "Ctrl+B - Жирный текст\n"
    "Ctrl+I - Курсив\n"
    "Ctrl+U - Подчеркивание");
}

void MainWindow::onTextChanged()
{
  m_documentModified = true;
  updateWindowTitle();
  updateStatusBar();
}

void MainWindow::onBoldToggled(bool checked)
{
  m_textEditor->setBold(checked);
}

void MainWindow::onItalicToggled(bool checked)
{
  m_textEditor->setItalic(checked);
}

void MainWindow::onUnderlineToggled(bool checked)
{
  m_textEditor->setUnderline(checked);
}

void MainWindow::onStrikethroughToggled(bool checked)
{
  m_textEditor->setStrikethrough(checked);
}

void MainWindow::updateStatusBar()
{
  m_positionLabel->setText(QString("Позиция: %1").arg(m_textEditor->getCurrentPosition()));
  m_lengthLabel->setText(QString("Длина: %1").arg(m_textEditor->getTextLength()));
}

void MainWindow::updateWindowTitle()
{
  QString title = "Текстовый редактор";
  if (!m_currentFileName.isEmpty()) {
    QFileInfo fileInfo(m_currentFileName);
    title += " - " + fileInfo.fileName();
  } else {
    title += " - Новый документ";
  }
  
  if (m_documentModified) {
    title += " *";
  }
  
  setWindowTitle(title);
}

void MainWindow::updateFormatButtons()
{
  m_boldAction->setChecked(m_textEditor->isBold());
  m_italicAction->setChecked(m_textEditor->isItalic());
  m_underlineAction->setChecked(m_textEditor->isUnderline());
  m_strikethroughAction->setChecked(m_textEditor->isStrikethrough());
}

void MainWindow::closeEvent(QCloseEvent *event)
{
  if (maybeSave()) {
    event->accept();
  } else {
    event->ignore();
  }
}

bool MainWindow::maybeSave()
{
  if (m_documentModified) {
    QMessageBox::StandardButton ret = QMessageBox::warning(this,
      "Текстовый редактор",
      "Документ был изменен.\n"
      "Сохранить изменения?",
      QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    
    if (ret == QMessageBox::Save) {
      onSaveDocument();
      return !m_documentModified;
    } else if (ret == QMessageBox::Cancel) {
      return false;
    }
  }
  return true;
}

void MainWindow::setCurrentFile(const QString &fileName)
{
  m_currentFileName = fileName;
  m_documentModified = false;
  updateWindowTitle();
}