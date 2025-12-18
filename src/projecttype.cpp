#include "projecttype.h"
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QJsonDocument>

// StrategyConfig implementation
QJsonObject StrategyConfig::toJson() const {
    QJsonObject obj;
    obj["type"] = static_cast<int>(type);
    obj["disabled_folder"] = disabledFolder;
    obj["disabled_extension"] = disabledExtension;
    obj["custom_script"] = customScript;
    return obj;
}

StrategyConfig StrategyConfig::fromJson(const QJsonObject &json) {
    StrategyConfig config;
    config.type = static_cast<StrategyType>(json["type"].toInt());
    config.disabledFolder = json["disabled_folder"].toString();
    config.disabledExtension = json["disabled_extension"].toString();
    config.customScript = json["custom_script"].toString();
    return config;
}

// ProjectType implementation
QJsonObject ProjectType::toJson() const {
    QJsonObject obj;
    obj["id"] = id;
    obj["name"] = name;
    obj["description"] = description;
    obj["icon"] = icon;
    obj["features"] = static_cast<int>(features);
    obj["strategy"] = strategy.toJson();
    obj["is_built_in"] = isBuiltIn;
    return obj;
}

ProjectType ProjectType::fromJson(const QJsonObject &json) {
    ProjectType type;
    type.id = json["id"].toString();
    type.name = json["name"].toString();
    type.description = json["description"].toString();
    type.icon = json["icon"].toString();
    type.features = static_cast<ProjectFeatures>(json["features"].toInt());
    type.strategy = StrategyConfig::fromJson(json["strategy"].toObject());
    type.isBuiltIn = json["is_built_in"].toBool();
    return type;
}

// ProjectTypeRegistry implementation
ProjectTypeRegistry& ProjectTypeRegistry::instance() {
    static ProjectTypeRegistry instance;
    return instance;
}

ProjectTypeRegistry::ProjectTypeRegistry() {
    initializeBuiltInTypes();
    loadCustomTypes();
}

void ProjectTypeRegistry::initializeBuiltInTypes() {
    // File Project Type
    ProjectType fileType;
    fileType.id = "file";
    fileType.name = "File Project";
    fileType.description = "Basic file organization with folders, tags, and search";
    fileType.icon = "";
    fileType.features = Feature_Categories | Feature_Tags | Feature_Notes | 
                       Feature_Preview | Feature_Search | Feature_Sorting | Feature_Bulk;
    fileType.strategy.type = Strategy_None;
    fileType.isBuiltIn = true;
    m_builtInTypes.append(fileType);
    
    // Mod Project Type
    ProjectType modType;
    modType.id = "mod";
    modType.name = "Mod Project";
    modType.description = "Game mod management with enable/disable functionality";
    modType.icon = "";
    modType.features = Feature_Categories | Feature_Tags | Feature_Notes | 
                      Feature_Preview | Feature_EnableDisable | Feature_Search | 
                      Feature_Sorting | Feature_Bulk;
    modType.strategy.type = Strategy_MoveToFolder;
    modType.strategy.disabledFolder = "_Disabled";
    modType.isBuiltIn = true;
    m_builtInTypes.append(modType);
    
    // Plugin Project Type
    ProjectType pluginType;
    pluginType.id = "plugin";
    pluginType.name = "Plugin Project";
    pluginType.description = "Plugin management with file renaming strategy";
    pluginType.icon = "";
    pluginType.features = Feature_Categories | Feature_Tags | Feature_Notes | 
                         Feature_Preview | Feature_EnableDisable | Feature_Search | 
                         Feature_Sorting | Feature_Bulk;
    pluginType.strategy.type = Strategy_Rename;
    pluginType.strategy.disabledExtension = ".disabled";
    pluginType.isBuiltIn = true;
    m_builtInTypes.append(pluginType);
}

QVector<ProjectType> ProjectTypeRegistry::getAllTypes() const {
    QVector<ProjectType> allTypes = m_builtInTypes;
    allTypes.append(m_customTypes);
    return allTypes;
}

ProjectType ProjectTypeRegistry::getType(const QString &id) const {
    // Check built-in types
    for (const ProjectType &type : m_builtInTypes) {
        if (type.id == id) {
            return type;
        }
    }
    
    // Check custom types
    for (const ProjectType &type : m_customTypes) {
        if (type.id == id) {
            return type;
        }
    }
    
    // Return file type as default
    return m_builtInTypes[0];
}

bool ProjectTypeRegistry::addCustomType(const ProjectType &type) {
    // Check if ID already exists
    for (const ProjectType &existing : m_builtInTypes) {
        if (existing.id == type.id) {
            return false; // Can't override built-in
        }
    }
    
    for (const ProjectType &existing : m_customTypes) {
        if (existing.id == type.id) {
            return false; // Already exists
        }
    }
    
    ProjectType customType = type;
    customType.isBuiltIn = false;
    m_customTypes.append(customType);
    
    return saveCustomTypes();
}

bool ProjectTypeRegistry::updateCustomType(const ProjectType &type) {
    for (int i = 0; i < m_customTypes.size(); ++i) {
        if (m_customTypes[i].id == type.id) {
            m_customTypes[i] = type;
            m_customTypes[i].isBuiltIn = false;
            return saveCustomTypes();
        }
    }
    return false;
}

bool ProjectTypeRegistry::deleteCustomType(const QString &id) {
    for (int i = 0; i < m_customTypes.size(); ++i) {
        if (m_customTypes[i].id == id) {
            m_customTypes.removeAt(i);
            return saveCustomTypes();
        }
    }
    return false;
}

QString ProjectTypeRegistry::getCustomTypesPath() const {
    QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (appData.isEmpty()) {
        appData = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
    }
    
    QDir dir(appData + "/TSFM");
    dir.mkpath(".");
    
    return dir.absolutePath() + "/project-types.json";
}

bool ProjectTypeRegistry::loadCustomTypes() {
    QString path = getCustomTypesPath();
    QFile file(path);
    
    if (!file.exists()) {
        return true; // No custom types yet
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    
    if (!doc.isArray()) {
        return false;
    }
    
    m_customTypes.clear();
    QJsonArray array = doc.array();
    
    for (const QJsonValue &value : array) {
        ProjectType type = ProjectType::fromJson(value.toObject());
        type.isBuiltIn = false; // Ensure custom types are marked correctly
        m_customTypes.append(type);
    }
    
    return true;
}

bool ProjectTypeRegistry::saveCustomTypes() {
    QJsonArray array;
    
    for (const ProjectType &type : m_customTypes) {
        array.append(type.toJson());
    }
    
    QJsonDocument doc(array);
    QFile file(getCustomTypesPath());
    
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    
    return true;
}
