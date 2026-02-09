#include <iostream>
#include "../include/DatabaseManager.h"
#include <vector>
#include <iomanip> // Tablo düzeni (std::setw) için gerekli
#include "../include/models/Book.h"

// Terminalde düzgün çizgiler çekmek için yardımcı fonksiyon
void printSeparator() {
    std::cout << std::string(90, '-') << std::endl;
}

// Enum'ı String'e çeviren yardımcı fonksiyon (Ekrana basmak için)
std::string statusToString(const BookStatus status) {
    switch (status) {
        case BookStatus::Available: return "Available";
        case BookStatus::Borrowed:  return "Borrowed";
        case BookStatus::Lost:      return "Lost";
        case BookStatus::Reserved:  return "Reserved";
        default: return "Unknown";
    }
}

int main() {
    // 1. ADIM: Veritabanı Bağlantısı
    // Not: "data" klasörünün proje dizininde olduğundan emin ol!
    DatabaseManager db("../data/libracore.db");

    std::cout << "\n[INIT] Veritabani baslatiliyor..." << std::endl;
    if (!db.createTables()) {
        std::cerr << "!!! HATA: Tablolar olusturulamadi. Program sonlandiriliyor." << std::endl;
        return -1;
    }
    std::cout << "[OK] Tablolar hazir.\n" << std::endl;

    // 2. ADIM: Kitap Ekleme Senaryosu (Validasyon Testi)
    std::cout << "[TEST 1] Ornek kitaplar ekleniyor..." << std::endl;
    printSeparator();

    try {
        // ID'yi 0 veriyoruz çünkü veritabanı Auto-Increment ile kendi atayacak.
        Book b1(0, "The C++ Programming Language", "Bjarne Stroustrup", "978-0321563842", BookStatus::Available);
        Book b2(0, "Clean Code", "Robert C. Martin", "978-0132350884", BookStatus::Borrowed);
        Book b3(0, "Effective Modern C++", "Scott Meyers", "978-1491903995", BookStatus::Available);

        // Veritabanına ekle
        if (db.addBook(b1)) std::cout << " -> Added: " << b1.getTitle() << std::endl;
        if (db.addBook(b2)) std::cout << " -> Added: " << b2.getTitle() << std::endl;
        if (db.addBook(b3)) std::cout << " -> Added: " << b3.getTitle() << std::endl;

        // Validasyon Hatası Testi (Yorumu kaldırıp deneyebilirsin)
        // Book bFail(0, "", "No Name", "000", BookStatus::Available); // Başlık boş olduğu için hata fırlatmalı

    } catch (const std::exception& e) {
        std::cerr << "!!! Validation Error: " << e.what() << std::endl;
    }
    std::cout << std::endl;

    // 3. ADIM: Listeleme ve Data Mapping Testi
    std::cout << "[TEST 2] Tum kitaplar listeleniyor..." << std::endl;
    std::vector<Book> allBooks = db.getAllBooks();

    if (allBooks.empty()) {
        std::cout << "Veritabaninda hic kitap bulunamadi." << std::endl;
    } else {
        // Tablo Başlığı
        printSeparator();
        std::cout << std::left
                  << std::setw(5)  << "ID"
                  << std::setw(35) << "Baslik"
                  << std::setw(25) << "Yazar"
                  << std::setw(15) << "ISBN"
                  << "Durum" << std::endl;
        printSeparator();

        // Satırları Listele
        for (const auto& book : allBooks) {
            std::cout << std::left
                      << std::setw(5)  << book.getId()
                      << std::setw(35) << book.getTitle()
                      << std::setw(25) << book.getAuthor()
                      << std::setw(15) << book.getIsbn()
                      << statusToString(book.getStatus()) << std::endl;
        }
        printSeparator();
    }

    // 4. ADIM: (Opsiyonel) Silme Testi
    /*
    std::cout << "\n[TEST 3] ID 1 siliniyor..." << std::endl;
    if (db.deleteBookById(1)) {
        std::cout << " -> Silme basarili." << std::endl;
    } else {
        std::cout << " -> Silme basarisiz (ID bulunamamis olabilir)." << std::endl;
    }
    */

    std::cout << "\nTum islemler tamamlandi. Cikis yapiliyor." << std::endl;
    return 0;
}