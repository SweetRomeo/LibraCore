//
// Created by berke on 3.02.2026.
//



#include "../../include/models/User.h"
#include <iostream>
#include <ostream>

#include "../../include/DatabaseManager.h"

User::User(int userId, std::string name, std::string email) : m_id(userId), m_name(name), m_email(email) {

}



