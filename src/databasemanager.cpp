#include "databasemanager.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

DatabaseManager::DatabaseManager()
    : m_storageLocation(AppData)
    , m_currentDatabase(nullptr)
    , m_currentGameId(-1)
{
    ensureStorageDirectoryExists();
}

DatabaseManager::~DatabaseManager()
{
    if (m_currentDatabase) {
        delete m_currentDatabase;
    }
}

void DatabaseManager::setStorageLocation(StorageLocation location)
{
    m_storageLocation = location;
    ensureStorageDirectoryExists();
}

QString DatabaseManager::getStoragePath() const
{
    if (m_storageLocation == AppData) {
        QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        return appData + "/TSFM";
    } else {
        return QDir::currentPath();
    }
}

QString DatabaseManager::getGamesFilePath() const
{
    return getStoragePath() + "/games.json";
}

QString DatabaseManager::getGameDatabasePath(qint64 gameId) const
{
    return getStoragePath() + QString("/game-%1.json").arg(gameId);
}

void DatabaseManager::ensureStorageDirectoryExists()
{
    QString path = getStoragePath();
    QDir dir;
    if (!dir.exists(path)) {
        dir.mkpath(path);
    }
}

bool DatabaseManager::loadGames()
{
    QString filePath = getGamesFilePath();
    
    QFile file(filePath);
    if (!file.exists()) {
        m_games.clear();
        return true; // Empty list is valid
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) {
        return false;
    }
    
    QJsonArray array = doc.array();
    m_games.clear();
    
    for (const QJsonValue &value : array) {
        if (value.isObject()) {
            Project game = Project::fromJson(value.toObject());
            m_games.append(game);
        }
    }
    
    return true;
}

bool DatabaseManager::saveGames()
{
    QString filePath = getGamesFilePath();
    
    QJsonArray array;
    for (const Project &game : m_games) {
        array.append(game.toJson());
    }
    
    QJsonDocument doc(array);
    
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    
    return true;
}

bool DatabaseManager::addGame(const Project &game)
{
    m_games.append(game);
    
    if (!saveGames()) {
        m_games.removeLast();
        return false;
    }
    
    // Create default database for this game
    Database defaultDb;
    defaultDb.root_folder = "";  // Will be set by user in dialog
    defaultDb.disabled_folder = "_Disabled";
    defaultDb.projectTypeId = game.projectTypeId;
    
    // Create root category
    Category rootCategory;
    rootCategory.id = 1;
    rootCategory.name = "Root";
    rootCategory.parent_id = std::nullopt;
    rootCategory.expanded = true;
    defaultDb.categories.append(rootCategory);
    
    // Save to disk
    QString dbPath = getGameDatabasePath(game.id);
    QJsonDocument doc(defaultDb.toJson());
    
    QFile file(dbPath);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    
    return true;
}

bool DatabaseManager::updateGame(const Project &game)
{
    for (int i = 0; i < m_games.size(); ++i) {
        if (m_games[i].id == game.id) {
            m_games[i] = game;
            return saveGames();
        }
    }
    
    return false;
}

bool DatabaseManager::deleteGame(qint64 gameId)
{
    for (int i = 0; i < m_games.size(); ++i) {
        if (m_games[i].id == gameId) {
            m_games.removeAt(i);
            
            if (!saveGames()) {
                return false;
            }
            
            // Delete database file
            QString dbPath = getGameDatabasePath(gameId);
            QFile::remove(dbPath);
            
            return true;
        }
    }
    
    return false;
}

bool DatabaseManager::loadGameDatabase(qint64 gameId)
{
    QString filePath = getGameDatabasePath(gameId);
    
    QFile file(filePath);
    if (!file.exists()) {
        return false;
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return false;
    }
    
    if (m_currentDatabase) {
        delete m_currentDatabase;
    }
    
    m_currentDatabase = new Database(Database::fromJson(doc.object()));
    m_currentGameId = gameId;
    
    return true;
}

bool DatabaseManager::saveCurrentDatabase()
{
    if (!m_currentDatabase || m_currentGameId < 0) {
        return false;
    }
    
    QString filePath = getGameDatabasePath(m_currentGameId);
    
    QJsonDocument doc(m_currentDatabase->toJson());
    
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    
    return true;
}
