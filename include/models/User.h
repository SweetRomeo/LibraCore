//
// Created by berke on 3.02.2026.
//

#ifndef LIBRACORE_USER_H
#define LIBRACORE_USER_H
#include "../../include/DatabaseManager.h"
#include <string>

class User {
    int m_id;
    std::string m_name;
    std::string m_email;
public:
    User(int userId, std::string name, std::string email);
    ~User();
    void setId(int userId);
    [[nodiscard]]int getId()const;
    void setName(std::string name);
    [[nodiscard]] std::string getName()const;
    void setEmail(std::string email);
    [[nodiscard]] std::string getEmail()const;
};

#endif //LIBRACORE_USER_H