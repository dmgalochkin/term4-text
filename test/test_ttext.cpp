#include <gtest/gtest.h>
#include "TText.h"

TEST(TTextTest, BasicConstructor) {
    TText paragraph(PARAGRAPH);
    EXPECT_EQ(paragraph.GetLevel(), PARAGRAPH);
    EXPECT_EQ(paragraph.GetData(), '\0');
}

TEST(TTextTest, CharConstructor) {
    TText letter('A');
    EXPECT_EQ(letter.GetLevel(), LETTER);
    EXPECT_EQ(letter.GetData(), 'A');
}

TEST(TTextTest, FromStringSimple) {
    string testText = "Hello world";
    TText* root = TText::FromString(testText);
    
    EXPECT_EQ(root->GetLevel(), TEXT);
    
    // Проверяем, что есть параграф
    TText* paragraph = root->GetDown();
    ASSERT_NE(paragraph, nullptr);
    EXPECT_EQ(paragraph->GetLevel(), PARAGRAPH);
    
    delete root;
}

TEST(TTextTest, ToStringRoundTrip) {
    string original = "Hello world\nSecond line";
    TText* root = TText::FromString(original);
    string reconstructed = root->ToString();
    
    EXPECT_EQ(original, reconstructed);
    
    delete root;
}

TEST(TTextTest, EmptyString) {
    string empty = "";
    TText* root = TText::FromString(empty);
    
    EXPECT_EQ(root->GetLevel(), TEXT);
    EXPECT_EQ(root->GetDown(), nullptr);
    
    string result = root->ToString();
    EXPECT_EQ(result, "");
    
    delete root;
}

TEST(TTextTest, SingleWord) {
    string testText = "Hello";
    TText* root = TText::FromString(testText);
    
    string reconstructed = root->ToString();
    EXPECT_EQ(testText, reconstructed);
    
    delete root;
}

TEST(TTextTest, MultipleWords) {
    string testText = "Hello beautiful world";
    TText* root = TText::FromString(testText);
    
    string reconstructed = root->ToString();
    EXPECT_EQ(testText, reconstructed);
    
    delete root;
}