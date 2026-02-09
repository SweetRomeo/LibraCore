//
// Created by berke on 3.02.2026.
//

#ifndef LIBRACORE_DATABASEMANAGER_H
#define LIBRACORE_DATABASEMANAGER_H
#include <string>
#include <vector>
#include "../src/sqlite3.h"
#include "models/User.h"
#include "models/Book.h"

class DatabaseManager {
    sqlite3 *db = nullptr;
    char *zErrMsg = nullptr;
public:
    explicit DatabaseManager(const std::string& dbPath);
    ~DatabaseManager();
    [[nodiscard]]bool openConnection(const std::string& dbPath);
    void closeConnection();
    bool executeQuery(const std::string& query);
    bool createTables();
    [[nodiscard]] bool addUser(const User&) const;
    [[nodiscard]] bool addBook(const Book&) const;
    [[nodiscard]] bool deleteBookById(int bookId) const;
    [[nodiscard]] bool deleteUserById(int userId) const;
    [[nodiscard]] bool updateBookStatus(int bookId, BookStatus& newStatus) const;
    [[nodiscard]] std::vector<Book> getAllBooks() const;
};

#endif //LIBRACORE_DATABASEMANAGER_H