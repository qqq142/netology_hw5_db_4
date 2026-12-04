#ifndef CLIENTMANAGER_H
#define CLIENTMANAGER_H

#include <pqxx/pqxx>
#include <string>
#include <vector>

class ClientManager {
public:

    explicit ClientManager(const std::string& connStr);
    ~ClientManager() = default;

    void createTables();

    int addClient(const std::string& firstName, const std::string& lastName, const std::string& email);

    void addPhone(int clientId, const std::string& phone);

    void updateClient(int clientId, const std::string& firstName, const std::string& lastName, const std::string& email);

    void deletePhone(int phoneId);

    void deleteClient(int clientId);

    std::vector<int> findClients(const std::string& query);

private:
    pqxx::connection m_conn;
};

#endif // CLIENTMANAGER_H
