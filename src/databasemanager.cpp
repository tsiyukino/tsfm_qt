#include "databasemanager.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>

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
        // AppDataLocation already includes app name (TSFM)
        // Returns: C:\Users\user\AppData\Roaming\TSFM
        QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        return appData;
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
    return getGameFolder(gameId) + "/game.json";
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
        return true;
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
    
    Database defaultDb;
    defaultDb.root_folder = "";
    defaultDb.disabled_folder = "_Disabled";
    defaultDb.projectTypeId = game.projectTypeId;
    
    Category rootCategory;
    rootCategory.id = 1;
    rootCategory.name = "Root";
    rootCategory.parent_id = std::nullopt;
    rootCategory.expanded = true;
    defaultDb.categories.append(rootCategory);
    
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
    qDebug() << "DatabaseManager::deleteGame called with ID:" << gameId;
    qDebug() << "Current games count:" << m_games.size();
    
    for (int i = 0; i < m_games.size(); ++i) {
        qDebug() << "Checking game" << i << "with ID:" << m_games[i].id;
        if (m_games[i].id == gameId) {
            qDebug() << "Found matching game at index" << i << ", deleting...";
            m_games.removeAt(i);
            
            if (!saveGames()) {
                qDebug() << "Failed to save games after deletion";
                return false;
            }
            
            // Delete entire game folder
            QString gameFolder = getGameFolder(gameId);
            qDebug() << "Removing game folder:" << gameFolder;
            
            QDir dir(gameFolder);
            if (dir.exists()) {
                if (dir.removeRecursively()) {
                    qDebug() << "Game folder deleted successfully";
                } else {
                    qDebug() << "Warning: Failed to delete game folder completely";
                }
            }
            
            qDebug() << "Game deleted successfully";
            return true;
        }
    }
    
    qDebug() << "Game ID not found in list!";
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
    
    // Ensure game folder exists
    QString gameFolder = getGameFolder(m_currentGameId);
    QDir dir;
    if (!dir.exists(gameFolder)) {
        if (!dir.mkpath(gameFolder)) {
            qDebug() << "Failed to create game folder:" << gameFolder;
            return false;
        }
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

QString DatabaseManager::getGameFolder(qint64 gameId) const
{
    return getStoragePath() + QString("/game-%1").arg(gameId);
}

QString DatabaseManager::copyGamePreviewImage(qint64 gameId, const QString &sourcePath)
{
    qDebug() << "copyGamePreviewImage called - gameId:" << gameId << "source:" << sourcePath;
    
    // Clean up the source path
    QString cleanSource = sourcePath;
    if (cleanSource.startsWith("file:///")) {
        cleanSource = cleanSource.mid(8); // Remove "file:///"
    }
    
    qDebug() << "Cleaned source path:" << cleanSource;
    
    // Check if source file exists
    QFileInfo sourceInfo(cleanSource);
    if (!sourceInfo.exists()) {
        qDebug() << "Source file does not exist!";
        return QString();
    }
    
    // Create game folder
    QString gameFolder = getGameFolder(gameId);
    QDir dir;
    if (!dir.exists(gameFolder)) {
        qDebug() << "Creating game folder:" << gameFolder;
        if (!dir.mkpath(gameFolder)) {
            qDebug() << "Failed to create game folder!";
            return QString();
        }
    }
    
    // Get file extension
    QString extension = sourceInfo.suffix();
    if (extension.isEmpty()) {
        extension = "png"; // Default extension
    }
    
    // Destination path
    QString destFileName = QString("preview.%1").arg(extension);
    QString destPath = gameFolder + "/" + destFileName;
    
    qDebug() << "Copying to:" << destPath;
    
    // Remove old preview if exists
    if (QFile::exists(destPath)) {
        qDebug() << "Removing old preview...";
        QFile::remove(destPath);
    }
    
    // Copy file
    if (!QFile::copy(cleanSource, destPath)) {
        qDebug() << "Failed to copy file!";
        return QString();
    }
    
    qDebug() << "File copied successfully!";
    
    // Return relative path for storage
    QString relativePath = QString("game-%1/%2").arg(gameId).arg(destFileName);
    qDebug() << "Returning relative path:" << relativePath;
    
    return relativePath;
}

bool DatabaseManager::ensureGameDatabaseExists(qint64 gameId)
{
    // If already loaded, return true
    if (m_currentGameId == gameId && m_currentDatabase) {
        return true;
    }
    
    // Try to load existing database
    if (loadGameDatabase(gameId)) {
        return true;
    }
    
    // Create new database
    qDebug() << "Creating new database for game:" << gameId;
    
    delete m_currentDatabase;
    m_currentDatabase = new Database();
    m_currentGameId = gameId;
    
    // Create root category
    Category rootCat;
    rootCat.id = 1;
    rootCat.name = "Root";
    rootCat.parent_id = std::nullopt;
    rootCat.expanded = true;
    m_currentDatabase->categories.append(rootCat);
    
    // Save the new database
    if (!saveCurrentDatabase()) {
        qDebug() << "Failed to save new database!";
        return false;
    }
    
    qDebug() << "New database created successfully";
    return true;
}
