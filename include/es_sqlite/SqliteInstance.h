#pragma once
#include <mutex>
#include "SqliteConnection.h"

namespace es_sqlite
{
    class SqliteInstanceManager
    {
    public:
        SqliteConnection& GetInstance(const std::string &path)
        {
            std::lock_guard<std::mutex> lock(m_mutex);

            auto it = m_connections.find(path);
            if (it == m_connections.end()) {
                it = m_connections.emplace(path, path).first;
            }

            return it->second;
        }

    private:
        std::map<std::string, SqliteConnection> m_connections;
        std::mutex m_mutex;
    };

    class SqliteInstance
    {
    public:
        SqliteInstance();
        ~SqliteInstance();

        static SqliteConnection& GetConnection(const std::string &path)
        {
            static SqliteInstanceManager instanceManager;

            return instanceManager.GetInstance(path);
        }
    };
}