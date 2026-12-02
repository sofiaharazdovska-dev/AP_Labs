#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>

// Підключаємо файл із кодом лабораторної роботи
#define main lab_main
#include "lab12.1.c++.cpp"
#undef main

// 1. Тест функції перевірки цифри IsDigitChar
TEST(CopyNonDigitsBINTest, IsDigitCharCheck) {
    EXPECT_TRUE(IsDigitChar('0'));
    EXPECT_TRUE(IsDigitChar('5'));
    EXPECT_TRUE(IsDigitChar('9'));

    EXPECT_FALSE(IsDigitChar('a'));
    EXPECT_FALSE(IsDigitChar('Z'));
    EXPECT_FALSE(IsDigitChar(' '));
    EXPECT_FALSE(IsDigitChar('+'));
    EXPECT_FALSE(IsDigitChar('\n'));
}

// 2. Тест переписування символів без цифр (змішаний текст)
TEST(CopyNonDigitsBINTest, MixedDigitsAndCharacters) {
    const string src = "test_src_12_1_mixed.bin";
    const string dst = "test_dst_12_1_mixed.bin";

    std::ofstream fout(src, std::ios::binary);
    string input = "Hello123 World45! 0987 +-=";
    fout.write(input.data(), input.size());
    fout.close();

    EXPECT_TRUE(CopyNonDigitsBIN(src, dst));

    std::ifstream fin(dst, std::ios::binary);
    string actual((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
    fin.close();

    EXPECT_EQ(actual, "Hello World!  +-=");

    std::remove(src.c_str());
    std::remove(dst.c_str());
}

// 3. Тест із файлом, який містить лише цифри (результат має бути порожнім)
TEST(CopyNonDigitsBINTest, OnlyDigitsFile) {
    const string src = "test_src_12_1_digits.bin";
    const string dst = "test_dst_12_1_digits.bin";

    std::ofstream fout(src, std::ios::binary);
    string input = "01234567899876543210";
    fout.write(input.data(), input.size());
    fout.close();

    EXPECT_TRUE(CopyNonDigitsBIN(src, dst));

    std::ifstream fin(dst, std::ios::binary);
    string actual((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
    fin.close();

    EXPECT_EQ(actual, "");

    std::remove(src.c_str());
    std::remove(dst.c_str());
}

// 4. Тест із порожнім вхідним файлом та неіснуючим файлом
TEST(CopyNonDigitsBINTest, EmptyAndNonExistentFile) {
    const string emptySrc = "test_src_12_1_empty.bin";
    const string emptyDst = "test_dst_12_1_empty.bin";

    std::ofstream fout(emptySrc, std::ios::binary);
    fout.close();

    EXPECT_TRUE(CopyNonDigitsBIN(emptySrc, emptyDst));

    std::ifstream fin(emptyDst, std::ios::binary);
    string actual((std::istreambuf_iterator<char>(fin)), std::istreambuf_iterator<char>());
    fin.close();

    EXPECT_EQ(actual, "");

    std::remove(emptySrc.c_str());
    std::remove(emptyDst.c_str());

    // Неіснуючий вхідний файл
    EXPECT_FALSE(CopyNonDigitsBIN("non_existent_file_12_1.bin", "out_12_1.bin"));
    std::remove("out_12_1.bin");
}