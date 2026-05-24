#include "TextEditorWidget.h"
#include "TTextStorage.h"
#include <QTextDocument>
#include <QTextBlock>
#include <QFileInfo>
#include <QTextStream>
#include <QFile>
#include <QMessageBox>

TextEditorWidget::TextEditorWidget(QWidget *parent)
  : QTextEdit(parent), m_textData(nullptr), m_updating(false)
{
  setupEditor();
  connectSignals();
  
  m_textData = new TText(TEXT);
}

TextEditorWidget::~TextEditorWidget()
{
  if (m_textData) {
    delete m_textData;
  }
}

void TextEditorWidget::setupEditor()
{
  setAcceptRichText(true);
  setLineWrapMode(QTextEdit::WidgetWidth);
  
  QFont font("Arial", 12);
  setFont(font);
  
  setTabStopDistance(40);
}

void TextEditorWidget::connectSignals()
{
  connect(this, &QTextEdit::textChanged, this, &TextEditorWidget::onTextChanged);
  connect(this, &QTextEdit::cursorPositionChanged, this, &TextEditorWidget::onCursorPositionChanged);
  connect(this, &QTextEdit::selectionChanged, this, &TextEditorWidget::onSelectionChanged);
}

void TextEditorWidget::setTextFromTText(TText* text)
{
  if (!text) return;
  
  m_updating = true;
  
  QString content = tTextToString(text);
  setPlainText(content);
  
  m_storage.setText(content);
  
  if (m_textData) {
    delete m_textData;
  }
  m_textData = text->Clone();
  
  m_updating = false;
  emit textModified();
}

void TextEditorWidget::setTextContent(const QString& text)
{
  m_updating = true;
  
  setPlainText(text);
  
  m_storage.setText(text);
  
  if (m_textData) {
    delete m_textData;
  }
  m_textData = stringToTText(text);
  
  m_updating = false;
  emit textModified();
}

QString TextEditorWidget::getTextContent() const
{
  return m_storage.getText();
}

TText* TextEditorWidget::getTextAsTText()
{
  updateTTextFromEditor();
  return m_textData ? m_textData->Clone() : nullptr;
}

void TextEditorWidget::clearText()
{
  clear();
  if (m_textData) {
    delete m_textData;
    m_textData = new TText(TEXT);
  }
  emit textModified();
}

void TextEditorWidget::setBold(bool bold)
{
  QTextCharFormat format;
  format.setFontWeight(bold ? QFont::Bold : QFont::Normal);
  mergeCurrentCharFormat(format);
  emit formatChanged();
}

void TextEditorWidget::setItalic(bool italic)
{
  QTextCharFormat format;
  format.setFontItalic(italic);
  mergeCurrentCharFormat(format);
  emit formatChanged();
}

void TextEditorWidget::setUnderline(bool underline)
{
  QTextCharFormat format;
  format.setFontUnderline(underline);
  mergeCurrentCharFormat(format);
  emit formatChanged();
}

void TextEditorWidget::setStrikethrough(bool strikethrough)
{
  QTextCharFormat format;
  format.setFontStrikeOut(strikethrough);
  mergeCurrentCharFormat(format);
  emit formatChanged();
}

bool TextEditorWidget::isBold() const
{
  return currentCharFormat().fontWeight() == QFont::Bold;
}

bool TextEditorWidget::isItalic() const
{
  return currentCharFormat().fontItalic();
}

bool TextEditorWidget::isUnderline() const
{
  return currentCharFormat().fontUnderline();
}

bool TextEditorWidget::isStrikethrough() const
{
  return currentCharFormat().fontStrikeOut();
}

bool TextEditorWidget::loadFromFile(const QString& fileName)
{
  if (m_storage.loadFromFile(fileName)) {
    m_updating = true;
    
    setPlainText(m_storage.getText());
    
    updateTTextFromEditor();
    
    m_updating = false;
    emit textModified();
    return true;
  }
  
  return false;
}

bool TextEditorWidget::saveToFile(const QString& fileName)
{
  if (!m_updating) {
    m_storage.setText(toPlainText());
  }
  
  return m_storage.saveToFile(fileName);
}

int TextEditorWidget::getTextLength() const
{
  return toPlainText().length();
}

int TextEditorWidget::getCurrentPosition() const
{
  return textCursor().position();
}

QString TextEditorWidget::getCurrentWord() const
{
  QTextCursor cursor = textCursor();
  cursor.select(QTextCursor::WordUnderCursor);
  return cursor.selectedText();
}

void TextEditorWidget::keyPressEvent(QKeyEvent *event)
{
  QTextEdit::keyPressEvent(event);
  
  if (!m_updating) {
    updateTTextFromEditor();
  }
}

void TextEditorWidget::mousePressEvent(QMouseEvent *event)
{
  QTextEdit::mousePressEvent(event);
  emit cursorPositionChanged(getCurrentPosition());
}

void TextEditorWidget::onTextChanged()
{
  if (!m_updating) {
    preserveFormattingDuringUpdate();
    
    m_storage.setText(toPlainText());
    
    updateTTextFromEditor();
    
    emit textModified();
  }
}

void TextEditorWidget::onCursorPositionChanged()
{
  emit cursorPositionChanged(getCurrentPosition());
  emit formatChanged();
}

void TextEditorWidget::onSelectionChanged()
{
  emit selectionChanged();
  emit formatChanged();
}

void TextEditorWidget::updateTTextFromEditor()
{
  if (m_updating) return;
  
  QString content = toPlainText();
  
  if (m_textData) {
    delete m_textData;
  }
  
  m_textData = stringToTText(content);
}

void TextEditorWidget::updateEditorFromTText()
{
  if (!m_textData || m_updating) return;
  
  m_updating = true;
  QString content = tTextToString(m_textData);
  setPlainText(content);
  m_updating = false;
}

QString TextEditorWidget::tTextToString(TText* text)
{
  if (!text) return QString();
  return QString::fromStdString(text->ToString());
}

TText* TextEditorWidget::stringToTText(const QString& str)
{
  return TText::FromString(str.toStdString());
}

void TextEditorWidget::applyTTextPropertiesToFormat(const TTextProperties& properties, QTextCharFormat& format)
{
  format.setFontWeight(properties.HasProperty(ETextFlags::Bold) ? QFont::Bold : QFont::Normal);
  format.setFontItalic(properties.HasProperty(ETextFlags::Italic));
  format.setFontUnderline(properties.HasProperty(ETextFlags::Underline));
  format.setFontStrikeOut(properties.HasProperty(ETextFlags::Strikethrough));
}

void TextEditorWidget::applyFormatToTTextProperties(const QTextCharFormat& format, TTextProperties& properties)
{
  properties.ClearAll();
  
  if (format.fontWeight() == QFont::Bold) {
    properties.SetProperty(ETextFlags::Bold);
  }
  if (format.fontItalic()) {
    properties.SetProperty(ETextFlags::Italic);
  }
  if (format.fontUnderline()) {
    properties.SetProperty(ETextFlags::Underline);
  }
  if (format.fontStrikeOut()) {
    properties.SetProperty(ETextFlags::Strikethrough);
  }
}

void TextEditorWidget::applyFormattingToRange(int start, int length, const TTextProperties& properties)
{
  QTextCursor cursor = textCursor();
  cursor.setPosition(start);
  cursor.setPosition(start + length, QTextCursor::KeepAnchor);
  
  QTextCharFormat format;
  applyTTextPropertiesToFormat(properties, format);
  cursor.mergeCharFormat(format);
}

TTextProperties TextEditorWidget::getFormattingAtPosition(int position)
{
  QTextCursor cursor = textCursor();
  cursor.setPosition(position);
  
  QTextCharFormat format = cursor.charFormat();
  TTextProperties properties;
  applyFormatToTTextProperties(format, properties);
  
  return properties;
}

void TextEditorWidget::preserveFormattingDuringUpdate()
{
  if (m_updating) return;
  
  QString currentText = toPlainText();
  
  for (int i = 0; i < currentText.length(); ++i) {
    TTextProperties props = getFormattingAtPosition(i);
    
    TText* character = m_storage.getCharacterAt(i);
    if (character) {
      character->SetProperties(props);
    }
  }
}

void TextEditorWidget::restoreFormattingFromTTextStorage()
{
  if (m_updating) return;
  
  m_updating = true;
  
  QString text = toPlainText();
  
  QTextCursor cursor = textCursor();
  cursor.beginEditBlock();
  
  for (int i = 0; i < text.length(); ++i) {
    TText* character = m_storage.getCharacterAt(i);
    if (character) {
      TTextProperties props = character->GetProperties();
      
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