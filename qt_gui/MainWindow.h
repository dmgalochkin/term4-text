#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMenuBar>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QToolBar>
#include <QPushButton>

class TextEditorWidget;

class MainWindow : public QMainWindow
{
  Q_OBJECT

public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private slots:
  void onNewDocument();
  void onOpenDocument();
  void onSaveDocument();
  void onSaveAsDocument();
  void onExit();
  void onAbout();
  void onShowHelp();
  void onTextChanged();
  void onBoldToggled(bool checked);
  void onItalicToggled(bool checked);
  void onUnderlineToggled(bool checked);
  void onStrikethroughToggled(bool checked);

private:
  void setupUI();
  void setupMenuBar();
  void setupToolBar();
  void setupStatusBar();
  void setupConnections();
  void updateStatusBar();
  void updateWindowTitle();
  void updateFormatButtons();

  TextEditorWidget *m_textEditor;
  QLabel *m_statusLabel;
  QLabel *m_positionLabel;
  QLabel *m_lengthLabel;
  
  QAction *m_newAction;
  QAction *m_openAction;
  QAction *m_saveAction;
  QAction *m_saveAsAction;
  QAction *m_exitAction;
  QAction *m_aboutAction;
  QAction *m_helpAction;
  
  QAction *m_boldAction;
  QAction *m_italicAction;
  QAction *m_underlineAction;
  QAction *m_strikethroughAction;
  
  QString m_currentFileName;
  bool m_documentModified;

protected:
  void closeEvent(QCloseEvent *event) override;
  bool maybeSave();
  void setCurrentFile(const QString &fileName);
};

#endif // MAINWINDOW_H