#include "clientManager.h"
#include <iostream>

ClientManager::ClientManager(const std::string& connStr) : m_conn(connStr) {}

void ClientManager::createTables() {
    pqxx::work txn(m_conn);
    txn.exec(
        "CREATE TABLE IF NOT EXISTS clients ("
        "    id SERIAL PRIMARY KEY,"
        "    first_name VARCHAR(50) NOT NULL,"
        "    last_name VARCHAR(50) NOT NULL,"
        "    email VARCHAR(100) UNIQUE"
        ");"
        );
    txn.exec(
        "CREATE TABLE IF NOT EXISTS phones ("
        "    id SERIAL PRIMARY KEY,"
        "    client_id INTEGER NOT NULL REFERENCES clients(id) ON DELETE CASCADE,"
        "    phone_number VARCHAR(20) NOT NULL"
        ");"
        );
    txn.commit();
    std::cout << "Tables created successfully.\n";
}

int ClientManager::addClient(const std::string& firstName, const std::string& lastName, const std::string& email) {
    pqxx::work txn(m_conn);
    pqxx::result res = txn.exec(
        "INSERT INTO clients (first_name, last_name, email) "
        "VALUES ($1, $2, $3) RETURNING id;",
        pqxx::params{firstName, lastName, email}
        );
    int id = res[0][0].as<int>();
    txn.commit();
    std::cout << "Client added with ID: " << id << "\n";
    return id;
}

void ClientManager::addPhone(int clientId, const std::string& phone) {
    pqxx::work txn(m_conn);
    txn.exec(
        "INSERT INTO phones (client_id, phone_number) VALUES ($1, $2);",
        pqxx::params{clientId, phone}
        );
    txn.commit();
    std::cout << "Phone added for client " << clientId << "\n";
}

void ClientManager::updateClient(int clientId, const std::string& firstName, const std::string& lastName, const std::string& email) {
    pqxx::work txn(m_conn);
    std::string sql = "UPDATE clients SET ";
    std::vector<std::string> updates;
    pqxx::params params;

    if (!firstName.empty()) { updates.push_back("first_name = $" + std::to_string(params.size() + 1)); params.append(firstName); }
    if (!lastName.empty())  { updates.push_back("last_name = $"  + std::to_string(params.size() + 1)); params.append(lastName); }
    if (!email.empty())     { updates.push_back("email = $"     + std::to_string(params.size() + 1)); params.append(email); }

    if (updates.empty()) {
        std::cout << "Nothing to update.\n";
        return;
    }

    for (size_t i = 0; i < updates.size(); ++i) {
        sql += updates[i] + (i + 1 < updates.size() ? ", " : "");
    }
    sql += " WHERE id = $" + std::to_string(params.size() + 1) + ";";
    params.append(clientId);

    txn.exec(sql, params);
    txn.commit();
    std::cout << "Client " << clientId << " updated.\n";
}

void ClientManager::deletePhone(int phoneId) {
    pqxx::work txn(m_conn);
    txn.exec("DELETE FROM phones WHERE id = $1;", pqxx::params{phoneId});
    txn.commit();
    std::cout << "Phone " << phoneId << " deleted.\n";
}

void ClientManager::deleteClient(int clientId) {
    pqxx::work txn(m_conn);
    txn.exec("DELETE FROM clients WHERE id = $1;", pqxx::params{clientId});
    txn.commit();
    std::cout << "Client " << clientId << " and their phones deleted.\n";
}

std::vector<int> ClientManager::findClients(const std::string& query) {
    pqxx::work txn(m_conn);
    std::string sql =
        "SELECT c.id, c.first_name, c.last_name, c.email, p.phone_number "
        "FROM clients c "
        "LEFT JOIN phones p ON c.id = p.client_id "
        "WHERE c.first_name ILIKE $1 "
        "   OR c.last_name ILIKE $1 "
        "   OR c.email ILIKE $1 "
        "   OR p.phone_number ILIKE $1;";
    std::string pattern = "%" + query + "%";
    pqxx::result res = txn.exec(sql, pqxx::params{pattern});

    std::vector<int> foundIds;

    std::cout << "Search results for '" << query << "':\n";
    for (const auto& row : res) {
        int id = row["id"].as<int>();
        foundIds.push_back(id);

        std::cout << "ID: " << id
                  << " | " << row["first_name"].as<std::string>()
                  << " " << row["last_name"].as<std::string>()
                  << " | Email: " << row["email"].as<std::string>("NULL")
                  << " | Phone: " << row["phone_number"].as<std::string>("none")
                  << "\n";
    }
    txn.commit();
    
    return foundIds;
}
