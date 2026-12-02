#include <gtest/gtest.h>
#include <stdio.h>
#include <string.h>

#define main lab_main
#include "lab.12.c.c"
#undef main

TEST(CopyNonDigitsBINCTest, IsDigitCharCheck) {
    EXPECT_TRUE(IsDigitChar('0'));
    EXPECT_TRUE(IsDigitChar('5'));
    EXPECT_TRUE(IsDigitChar('9'));

    EXPECT_FALSE(IsDigitChar('a'));
    EXPECT_FALSE(IsDigitChar('Z'));
    EXPECT_FALSE(IsDigitChar(' '));
    EXPECT_FALSE(IsDigitChar('+'));
    EXPECT_FALSE(IsDigitChar('\n'));
}

TEST(CopyNonDigitsBINCTest, MixedDigitsAndCharacters) {
    const char* src = "test_src_12_1_c_mixed.bin";
    const char* dst = "test_dst_12_1_c_mixed.bin";

    FILE* fout = fopen(src, "wb");
    const char* input = "Hello123 World45! 0987 +-=";
    fwrite(input, sizeof(char), strlen(input), fout);
    fclose(fout);

    EXPECT_TRUE(CopyNonDigitsBIN(src, dst));

    FILE* fin = fopen(dst, "rb");
    char buf[100] = {0};
    size_t len = fread(buf, sizeof(char), sizeof(buf) - 1, fin);
    buf[len] = '\0';
    fclose(fin);

    EXPECT_STREQ(buf, "Hello World!  +-=");

    remove(src);
    remove(dst);
}

TEST(CopyNonDigitsBINCTest, OnlyDigitsFile) {
    const char* src = "test_src_12_1_c_digits.bin";
    const char* dst = "test_dst_12_1_c_digits.bin";

    FILE* fout = fopen(src, "wb");
    const char* input = "01234567899876543210";
    fwrite(input, sizeof(char), strlen(input), fout);
    fclose(fout);

    EXPECT_TRUE(CopyNonDigitsBIN(src, dst));

    FILE* fin = fopen(dst, "rb");
    char buf[100] = {0};
    size_t len = fread(buf, sizeof(char), sizeof(buf) - 1, fin);
    fclose(fin);

    EXPECT_EQ(len, 0u);

    remove(src);
    remove(dst);
}

TEST(CopyNonDigitsBINCTest, EmptyAndNonExistentFile) {
    const char* emptySrc = "test_src_12_1_c_empty.bin";
    const char* emptyDst = "test_dst_12_1_c_empty.bin";

    FILE* fout = fopen(emptySrc, "wb");
    fclose(fout);

    EXPECT_TRUE(CopyNonDigitsBIN(emptySrc, emptyDst));

    FILE* fin = fopen(emptyDst, "rb");
    char buf[100] = {0};
    size_t len = fread(buf, sizeof(char), sizeof(buf) - 1, fin);
    fclose(fin);

    EXPECT_EQ(len, 0u);

    remove(emptySrc);
    remove(emptyDst);

    EXPECT_FALSE(CopyNonDigitsBIN("non_existent_file_12_1_c.bin", "out_12_1_c.bin"));
    remove("out_12_1_c.bin");
}
