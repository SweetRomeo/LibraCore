#include <iostream>
#include "../include/DatabaseManager.h"


int main() {
    DatabaseManager db("../data/libracore.db");
    if (!db.createTables())
    {
        std::cerr << "Failed to create table" << std::endl;
        return -1;
    }
    return 0;
}