#ifndef TEXTEDITORWIDGET_H
#define TEXTEDITORWIDGET_H

#include <QTextEdit>
#include <QTextCharFormat>
#include <QTextCursor>
#include <QFont>
#include <QString>
#include <QKeyEvent>
#include <QMouseEvent>

#include "TText.h"
#include "TTextProperties.h"
#include "TTextStorage.h"

class TextEditorWidget : public QTextEdit
{
  Q_OBJECT

public:
  explicit TextEditorWidget(QWidget *parent = nullptr);
  ~TextEditorWidget();

  void setTextFromTText(TText* text);
  TText* getTextAsTText();
  void clearText();
  
  void setTextContent(const QString& text);
  QString getTextContent() const;
  TTextStorage* getStorage() { return &m_storage; }
  
  void setBold(bool bold);
  void setItalic(bool italic);
  void setUnderline(bool underline);
  void setStrikethrough(bool strikethrough);
  
  bool isBold() const;
  bool isItalic() const;
  bool isUnderline() const;
  bool isStrikethrough() const;
  
  bool loadFromFile(const QString& fileName);
  bool saveToFile(const QString& fileName);
  
  int getTextLength() const;
  int getCurrentPosition() const;
  QString getCurrentWord() const;

signals:
  void textModified();
  void cursorPositionChanged(int position);
  void selectionChanged();
  void formatChanged();

protected:
  void keyPressEvent(QKeyEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;

private slots:
  void onTextChanged();
  void onCursorPositionChanged();
  void onSelectionChanged();

private:
  void setupEditor();
  void updateTTextFromEditor();
  void updateEditorFromTText();
  void applyTTextPropertiesToFormat(const TTextProperties& properties, QTextCharFormat& format);
  void applyFormatToTTextProperties(const QTextCharFormat& format, TTextProperties& properties);
  void connectSignals();
  
  QString tTextToString(TText* text);
  TText* stringToTText(const QString& str);
  
  void applyFormattingToRange(int start, int length, const TTextProperties& properties);
  TTextProperties getFormattingAtPosition(int position);
  
  void preserveFormattingDuringUpdate();
  void restoreFormattingFromTTextStorage();

  TText* m_textData;
  TTextStorage m_storage;
  bool m_updating;
};

#endif // TEXTEDITORWIDGET_H