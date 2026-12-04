#include <iostream>
#include <QCoreApplication>
#include "clientManager.h"

int main(int argc, char *argv[]) {
    QCoreApplication a(argc, argv);

    std::string connStr = "host=localhost port=5432 dbname=testdb user=postgres password=yourpassword";

    try {
        ClientManager manager(connStr);
        manager.createTables();

        int aliceId = manager.addClient("Alice", "Smith", "alice@example.com");
        int bobId   = manager.addClient("Bob", "Johnson", "bob@example.com");

        manager.addPhone(aliceId, "+7-900-123-45-67");
        manager.addPhone(aliceId, "+7-900-765-43-21");
        manager.addPhone(bobId, "+7-911-222-33-44");

        manager.updateClient(bobId, "", "Johnson-Smith", "bob.new@example.com");

        std::vector<int> aliceIds = manager.findClients("Alice");
        
        std::cout << "-> Returned IDs for 'Alice': ";
        for (int id : aliceIds) {
            std::cout << id << " ";
        }
        std::cout << "\n\n";

        manager.findClients("Johnson");
        manager.findClients("+7-900");

        manager.deletePhone(1);
        manager.deleteClient(bobId);

        manager.findClients("Bob");

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
