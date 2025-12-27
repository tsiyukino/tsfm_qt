#include "projectmanager.h"
#include <QDateTime>
#include <QFileInfo>
#include <QSet>
#include <QPair>

ProjectManager::ProjectManager(QObject *parent)
    : QObject(parent)
    , m_currentProjectId(-1)
    , m_currentCategoryId(1)
    , m_currentFileId(-1)
{
    m_dbManager = new DatabaseManager();
}

// Helper function to recursively add categories and their visible children
static void addCategoryWithChildren(const QVector<Category> &allCategories, const QSet<qint64> &visibleIds, const Category &parent, QVector<QPair<Category, int>> &result, int depth = 0)
{
    result.append(qMakePair(parent, depth));
    qDebug() << QString(depth * 2, ' ') << "addCategoryWithChildren:" << parent.name << "expanded:" << parent.expanded << "depth:" << depth;
    
    // Only add children if parent is expanded
    if (parent.expanded) {
        qDebug() << QString(depth * 2, ' ') << "  -> Parent is expanded, checking children...";
        // Find and add children with increased depth
        for (const Category &c : allCategories) {
            if (visibleIds.contains(c.id) && c.parent_id.has_value() && c.parent_id.value() == parent.id) {
                qDebug() << QString(depth * 2, ' ') << "  -> Found child:" << c.name << "in visibleIds, recursing...";
                addCategoryWithChildren(allCategories, visibleIds, c, result, depth + 1);
            }
        }
    } else {
        qDebug() << QString(depth * 2, ' ') << "  -> Parent is collapsed, skipping children";
    }
}

QVariantList ProjectManager::projects() const
{
    QVariantList list;
    for (const Project &p : m_dbManager->getGames()) {
        list.append(projectToVariant(p));
    }
    return list;
}

QVariantList ProjectManager::categories() const
{
    if (m_currentProjectId < 0) return QVariantList();
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return QVariantList();
    
    static int callCount = 0;
    callCount++;
    qDebug() << "=== Categories() called === (call #" << callCount << ")";
    qDebug() << "Total categories in DB:" << db->categories.size();
    
    // Build a set of visible category IDs
    QSet<qint64> visibleIds;
    
    // Root categories are always visible
    for (const Category &c : db->categories) {
        if (!c.parent_id.has_value() || c.parent_id.value() == 0) {
            visibleIds.insert(c.id);
            qDebug() << "Root category:" << c.name << "id:" << c.id;
        }
    }
    
    // Add children of expanded categories
    bool changed = true;
    while (changed) {
        changed = false;
        for (const Category &c : db->categories) {
            if (c.parent_id.has_value() && !visibleIds.contains(c.id)) {
                qint64 parentId = c.parent_id.value();
                if (visibleIds.contains(parentId)) {
                    // Check if parent is expanded
                    for (const Category &parent : db->categories) {
                        if (parent.id == parentId && parent.expanded) {
                            visibleIds.insert(c.id);
                            changed = true;
                            qDebug() << "Adding child:" << c.name << "id:" << c.id << "parentId:" << parentId << "(parent expanded)";
                            break;
                        } else if (parent.id == parentId && !parent.expanded) {
                            qDebug() << "Hiding child:" << c.name << "id:" << c.id << "parentId:" << parentId << "(parent collapsed)";
                        }
                    }
                }
            }
        }
    }
    
    // Build the list with only visible categories, sorted by hierarchy
    QVector<Category> sortedCategories;
    
    // Add root categories first
    for (const Category &c : db->categories) {
        if (visibleIds.contains(c.id) && (!c.parent_id.has_value() || c.parent_id.value() == 0)) {
            sortedCategories.append(c);
        }
    }
    
    // Add children recursively
    QVector<QPair<Category, int>> resultWithDepth;  // Category + depth
    for (const Category &root : sortedCategories) {
        addCategoryWithChildren(db->categories, visibleIds, root, resultWithDepth, 0);
    }
    
    // Convert to QVariantList
    QVariantList list;
    for (const auto &pair : resultWithDepth) {
        QVariantMap map = categoryToVariant(pair.first);
        map["depth"] = pair.second;
        list.append(map);
        qDebug() << "Visible category:" << pair.first.name << "id:" << pair.first.id 
                 << "parentId:" << (pair.first.parent_id.has_value() ? pair.first.parent_id.value() : -1)
                 << "depth:" << pair.second;
    }
    
    qDebug() << "=== End Categories() ===" ;
    return list;
}

QVariantList ProjectManager::files() const
{
    if (m_currentProjectId < 0) return QVariantList();
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return QVariantList();
    
    // Build set of category IDs to include (current + all descendants)
    QSet<qint64> categoryIds;
    categoryIds.insert(m_currentCategoryId);
    
    // Recursively find all child categories
    bool changed = true;
    while (changed) {
        changed = false;
        for (const Category &c : db->categories) {
            if (!categoryIds.contains(c.id) && c.parent_id.has_value() && categoryIds.contains(c.parent_id.value())) {
                categoryIds.insert(c.id);
                changed = true;
            }
        }
    }
    
    // Return files from current category and all its descendants
    QVariantList list;
    for (const Mod &m : db->mods) {
        if (categoryIds.contains(m.category_id)) {
            list.append(fileToVariant(m));
        }
    }
    return list;
}

QVariantMap ProjectManager::currentFile() const
{
    if (m_currentFileId < 0) return QVariantMap();
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return QVariantMap();
    
    for (const Mod &m : db->mods) {
        if (m.id == m_currentFileId) {
            return fileToVariant(m);
        }
    }
    return QVariantMap();
}

void ProjectManager::setCurrentProjectId(qint64 id)
{
    if (m_currentProjectId != id) {
        m_currentProjectId = id;
        qDebug() << "setCurrentProjectId:" << id;
        
        // Load or create the project's database
        if (id > 0) {
            if (m_dbManager->ensureGameDatabaseExists(id)) {
                qDebug() << "Game database ready";
                // Set default category to root (id=1)
                m_currentCategoryId = 1;
                // Load categories and files
                loadCategories();
                loadFiles(1);
                emit currentCategoryIdChanged();
            } else {
                qDebug() << "Failed to initialize game database!";
                emit errorOccurred("Failed to load game database");
            }
        }
        
        emit currentProjectIdChanged();
    }
}

void ProjectManager::setCurrentCategoryId(qint64 id)
{
    if (m_currentCategoryId != id) {
        m_currentCategoryId = id;
        emit currentCategoryIdChanged();
        loadFiles(id);
    }
}

void ProjectManager::loadProjects()
{
    m_dbManager->loadGames();
    emit projectsChanged();
}

void ProjectManager::loadProject(qint64 projectId)
{
    if (m_dbManager->loadGameDatabase(projectId)) {
        setCurrentProjectId(projectId);
        loadCategories();
        loadFiles(m_currentCategoryId);
    }
}

void ProjectManager::createProject(const QVariantMap &projectData)
{
    qDebug() << "ProjectManager::createProject called with data:" << projectData;
    
    Project project;
    project.id = QDateTime::currentMSecsSinceEpoch();
    project.name = projectData["name"].toString();
    project.description = projectData["description"].toString();
    project.root_folder = projectData["rootFolder"].toString();
    project.projectTypeId = projectData["projectTypeId"].toString();
    
    // Handle preview image - copy to game folder
    if (projectData.contains("image_path")) {
        QString imagePath = projectData["image_path"].toString();
        if (!imagePath.isEmpty()) {
            qDebug() << "Copying preview image from:" << imagePath;
            QString relativePath = m_dbManager->copyGamePreviewImage(project.id, imagePath);
            if (!relativePath.isEmpty()) {
                project.preview = relativePath;
                qDebug() << "Preview image stored at:" << relativePath;
            } else {
                qDebug() << "Failed to copy preview image";
            }
        }
    } else if (projectData.contains("preview")) {
        project.preview = projectData["preview"].toString();
    }
    
    qDebug() << "Adding game to database...";
    if (m_dbManager->addGame(project)) {
        qDebug() << "Game added successfully, reloading...";
        loadProjects();
        emit projectsChanged();
    } else {
        qDebug() << "Failed to add game!";
        emit errorOccurred("Failed to create project");
    }
}

void ProjectManager::updateProject(qint64 projectId, const QVariantMap &projectData)
{
    qDebug() << "ProjectManager::updateProject called with ID:" << projectId;
    qDebug() << "Update data:" << projectData;
    
    QVector<Project> projects = m_dbManager->getGames();
    bool found = false;
    
    for (Project &p : projects) {
        if (p.id == projectId) {
            found = true;
            qDebug() << "Found project to update:" << p.name;
            
            p.name = projectData["name"].toString();
            p.description = projectData["description"].toString();
            p.root_folder = projectData["rootFolder"].toString();
            p.projectTypeId = projectData["projectTypeId"].toString();
            
            // Handle preview image - copy to game folder if new image
            if (projectData.contains("image_path")) {
                QString imagePath = projectData["image_path"].toString();
                if (!imagePath.isEmpty()) {
                    // Check if it's a new file (not already in game folder)
                    if (imagePath.startsWith("file:///") || imagePath.contains(":/") || QFileInfo(imagePath).isAbsolute()) {
                        qDebug() << "New image selected, copying from:" << imagePath;
                        QString relativePath = m_dbManager->copyGamePreviewImage(projectId, imagePath);
                        if (!relativePath.isEmpty()) {
                            p.preview = relativePath;
                            qDebug() << "Preview image updated to:" << relativePath;
                        } else {
                            qDebug() << "Failed to copy preview image";
                        }
                    } else {
                        // Already a relative path, keep it
                        p.preview = imagePath;
                    }
                }
            } else if (projectData.contains("preview")) {
                p.preview = projectData["preview"].toString();
            }
            
            qDebug() << "Calling updateGame...";
            if (m_dbManager->updateGame(p)) {
                qDebug() << "Update successful, reloading projects...";
                loadProjects();
                emit projectsChanged();
            } else {
                qDebug() << "Update failed!";
                emit errorOccurred("Failed to update project");
            }
            break;
        }
    }
    
    if (!found) {
        qDebug() << "Project ID not found!";
        emit errorOccurred("Project not found");
    }
}

void ProjectManager::deleteProject(qint64 projectId)
{
    qDebug() << "ProjectManager::deleteProject called with ID:" << projectId;
    if (m_dbManager->deleteGame(projectId)) {
        qDebug() << "Delete successful, reloading projects...";
        loadProjects();
        emit projectsChanged();
    } else {
        qDebug() << "Delete failed!";
        emit errorOccurred("Failed to delete project");
    }
}

void ProjectManager::loadCategories()
{
    emit categoriesChanged();
}

void ProjectManager::createCategory(const QString &name, qint64 parentId)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    qDebug() << "createCategory called - name:" << name << "parentId:" << parentId;
    
    // Find the lowest unused ID
    QSet<qint64> usedIds;
    for (const Category &c : db->categories) {
        usedIds.insert(c.id);
    }
    
    qint64 newId = 1;
    while (usedIds.contains(newId)) {
        newId++;
    }
    
    Category category;
    category.id = newId;
    category.name = name;
    category.parent_id = parentId;
    category.expanded = true;
    
    qDebug() << "Creating category with id:" << category.id << "parent_id:" << category.parent_id;
    
    db->categories.append(category);
    m_dbManager->saveCurrentDatabase();
    loadCategories();
}

void ProjectManager::deleteCategory(qint64 categoryId)
{
    if (categoryId == 1) {
        emit errorOccurred("Cannot delete root category");
        return;
    }
    
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    // Find parent ID for moving files
    qint64 parentId = 1;
    for (const Category &c : db->categories) {
        if (c.id == categoryId && c.parent_id.has_value()) {
            parentId = c.parent_id.value();
            break;
        }
    }
    
    // Collect all IDs to delete (category + all descendants)
    QSet<qint64> toDelete;
    toDelete.insert(categoryId);
    
    // Recursively find all children
    bool changed = true;
    while (changed) {
        changed = false;
        for (const Category &c : db->categories) {
            if (!toDelete.contains(c.id) && c.parent_id.has_value() && toDelete.contains(c.parent_id.value())) {
                toDelete.insert(c.id);
                changed = true;
            }
        }
    }
    
    qDebug() << "Deleting category" << categoryId << "and" << (toDelete.size() - 1) << "children. IDs:" << toDelete;
    
    // Move all files from deleted categories to parent
    for (Mod &m : db->mods) {
        if (toDelete.contains(m.category_id)) {
            m.category_id = parentId;
        }
    }
    
    // Delete all categories in the set
    db->categories.removeIf([&toDelete](const Category &c) {
        return toDelete.contains(c.id);
    });
    
    m_dbManager->saveCurrentDatabase();
    setCurrentCategoryId(parentId);
    loadCategories();
}

void ProjectManager::toggleCategory(qint64 categoryId)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    qDebug() << "=== toggleCategory called for id:" << categoryId << "===";
    
    for (Category &c : db->categories) {
        qDebug() << "Checking category:" << c.name << "id:" << c.id;
        if (c.id == categoryId) {
            c.expanded = !c.expanded;
            qDebug() << "Category" << c.name << "expanded toggled to:" << c.expanded;
            m_dbManager->saveCurrentDatabase();
            loadCategories();  // This already emits categoriesChanged()
            return;
        }
    }
    qDebug() << "ERROR: Category ID" << categoryId << "not found!";
}

void ProjectManager::loadFiles(qint64 categoryId)
{
    setCurrentCategoryId(categoryId);
    emit filesChanged();
}

void ProjectManager::createFile(const QString &name, qint64 categoryId)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    // Find the lowest unused ID
    QSet<qint64> usedIds;
    for (const Mod &m : db->mods) {
        usedIds.insert(m.id);
    }
    
    qint64 newId = 1;
    while (usedIds.contains(newId)) {
        newId++;
    }
    
    Mod mod;
    mod.id = newId;
    mod.name = name;
    mod.category_id = categoryId;
    mod.enabled = true;
    mod.notes = "";
    
    db->mods.append(mod);
    m_dbManager->saveCurrentDatabase();
    emit filesChanged();
}

void ProjectManager::updateFile(qint64 fileId, const QVariantMap &fileData)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &m : db->mods) {
        if (m.id == fileId) {
            if (fileData.contains("name")) {
                m.name = fileData["name"].toString();
            }
            if (fileData.contains("notes")) {
                m.notes = fileData["notes"].toString();
            }
            if (fileData.contains("tags")) {
                QVariantList tagList = fileData["tags"].toList();
                m.tags.clear();
                for (const QVariant &v : tagList) {
                    m.tags.append(v.toString());
                }
            }
            if (fileData.contains("preview")) {
                m.preview = fileData["preview"].toString();
            }
            
            m_dbManager->saveCurrentDatabase();
            emit filesChanged();
            if (m_currentFileId == fileId) {
                emit currentFileChanged();
            }
            break;
        }
    }
}

void ProjectManager::deleteFile(qint64 fileId)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    db->mods.removeIf([fileId](const Mod &m) {
        return m.id == fileId;
    });
    
    m_dbManager->saveCurrentDatabase();
    emit filesChanged();
}

void ProjectManager::toggleFile(qint64 fileId)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &m : db->mods) {
        if (m.id == fileId) {
            m.enabled = !m.enabled;
            m_dbManager->saveCurrentDatabase();
            emit filesChanged();
            // Also emit currentFileChanged if this is the selected file
            if (m_currentFileId == fileId) {
                emit currentFileChanged();
            }
            break;
        }
    }
}

void ProjectManager::selectFile(qint64 fileId)
{
    m_currentFileId = fileId;
    emit currentFileChanged();
}

void ProjectManager::bulkEnable(const QVariantList &fileIds)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &m : db->mods) {
        for (const QVariant &v : fileIds) {
            if (m.id == v.toLongLong()) {
                m.enabled = true;
            }
        }
    }
    
    m_dbManager->saveCurrentDatabase();
    emit filesChanged();
}

void ProjectManager::bulkDisable(const QVariantList &fileIds)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &m : db->mods) {
        for (const QVariant &v : fileIds) {
            if (m.id == v.toLongLong()) {
                m.enabled = false;
            }
        }
    }
    
    m_dbManager->saveCurrentDatabase();
    emit filesChanged();
}

void ProjectManager::bulkDelete(const QVariantList &fileIds)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (const QVariant &v : fileIds) {
        qint64 fileId = v.toLongLong();
        db->mods.removeIf([fileId](const Mod &m) {
            return m.id == fileId;
        });
    }
    
    m_dbManager->saveCurrentDatabase();
    emit filesChanged();
}

void ProjectManager::moveFiles(const QVariantList &fileIds, qint64 targetCategoryId)
{
    Database *db = m_dbManager->getCurrentDatabase();
    if (!db) return;
    
    for (Mod &m : db->mods) {
        for (const QVariant &v : fileIds) {
            if (m.id == v.toLongLong()) {
                m.category_id = targetCategoryId;
            }
        }
    }
    
    m_dbManager->saveCurrentDatabase();
    emit filesChanged();
}

QVariantMap ProjectManager::projectToVariant(const Project &project) const
{
    QVariantMap map;
    map["id"] = project.id;
    map["name"] = project.name;
    map["description"] = project.description;
    map["projectTypeId"] = project.projectTypeId;
    map["rootFolder"] = project.root_folder;
    
    if (project.preview.has_value()) {
        QString previewPath = project.preview.value();
        map["preview"] = previewPath;
        
        // Convert relative path to full path for QML Image
        if (!previewPath.isEmpty() && !previewPath.startsWith("file:///") && !previewPath.startsWith("qrc:")) {
            QString fullPath = m_dbManager->getStoragePath() + "/" + previewPath;
            // Add timestamp to force image reload
            QString timestamp = QString::number(QDateTime::currentMSecsSinceEpoch());
            map["image_path"] = "file:///" + fullPath + "?" + timestamp;
        } else {
            map["image_path"] = previewPath;
        }
    }
    
    return map;
}

QVariantMap ProjectManager::categoryToVariant(const Category &category) const
{
    QVariantMap map;
    map["id"] = category.id;
    map["name"] = category.name;
    map["expanded"] = category.expanded;
    
    if (category.parent_id.has_value()) {
        map["parentId"] = category.parent_id.value();
    } else {
        map["parentId"] = -1;
    }
    
    // Check if this category has children in the actual database (not filtered list)
    Database *db = m_dbManager->getCurrentDatabase();
    bool hasChildren = false;
    if (db) {
        for (const Category &c : db->categories) {
            if (c.parent_id.has_value() && c.parent_id.value() == category.id) {
                hasChildren = true;
                break;
            }
        }
    }
    map["hasChildren"] = hasChildren;
    
    return map;
}

QVariantMap ProjectManager::fileToVariant(const Mod &file) const
{
    QVariantMap map;
    map["id"] = file.id;
    map["name"] = file.name;
    map["categoryId"] = file.category_id;
    map["enabled"] = file.enabled;
    map["notes"] = file.notes;
    
    QVariantList tags;
    for (const QString &tag : file.tags) {
        tags.append(tag);
    }
    map["tags"] = tags;
    
    if (file.preview.has_value()) {
        map["preview"] = file.preview.value();
    }
    
    return map;
}
