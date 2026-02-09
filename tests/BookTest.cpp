//
// Created by berke on 5.02.2026.
//

#include <gtest/gtest.h>
#include "../include/models/Book.h"

// 1. Başarılı oluşturma testi
TEST(BookTest, ValidBookCreation) {
    Book book(1, "Sefiller", "Victor Hugo", "1234567890", BookStatus::Available);
    EXPECT_EQ(book.getTitle(), "Sefiller");
    EXPECT_EQ(book.getAuthor(), "Victor Hugo");
    EXPECT_EQ(book.getStatus(), BookStatus::Available);
}

// 2. Geçersiz başlık testi (Hata fırlatmalı)
TEST(BookTest, EmptyTitleThrowsException) {
    EXPECT_THROW({
        Book book(1, "", "Yazar", "1234567890", BookStatus::Available);
    }, std::invalid_argument);
}

// 3. Status değiştirme testi
TEST(BookTest, StatusChangeWorks) {
    Book book(1, "Nutuk", "Atatürk", "9876543210", BookStatus::Available);
    book.setStatus(BookStatus::Borrowed);
    EXPECT_EQ(book.getStatus(), BookStatus::Borrowed);
}