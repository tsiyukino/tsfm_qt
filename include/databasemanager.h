#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QString>
#include <QVector>
#include <optional>
#include "datastructures.h"

class DatabaseManager
{
public:
    DatabaseManager();
    ~DatabaseManager();
    
    enum StorageLocation {
        AppData,
        LocalFolder
    };
    
    void setStorageLocation(StorageLocation location);
    StorageLocation getStorageLocation() const { return m_storageLocation; }
    QString getStoragePath() const;
    
    bool loadGames();
    bool saveGames();
    QVector<Project> getGames() const { return m_games; }
    bool addGame(const Project &game);
    bool updateGame(const Project &game);
    bool deleteGame(qint64 gameId);
    
    bool loadGameDatabase(qint64 gameId);
    Database* getCurrentDatabase() { return m_currentDatabase; }
    qint64 getCurrentGameId() const { return m_currentGameId; }
    
    bool saveCurrentDatabase();
    bool ensureGameDatabaseExists(qint64 gameId);
    QString copyGamePreviewImage(qint64 gameId, const QString &sourcePath);
    QString getGameFolder(qint64 gameId) const;
    
private:
    QString getGamesFilePath() const;
    QString getGameDatabasePath(qint64 gameId) const;
    void ensureStorageDirectoryExists();
    
    StorageLocation m_storageLocation;
    QVector<Project> m_games;
    Database *m_currentDatabase;
    qint64 m_currentGameId;
};

#endif // DATABASEMANAGER_H
