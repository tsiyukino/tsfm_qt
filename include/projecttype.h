#ifndef PROJECTTYPE_H
#define PROJECTTYPE_H

#include <QString>
#include <QVector>
#include <QJsonObject>
#include <QJsonArray>

// Define available features for project types
enum ProjectFeature {
    Feature_Categories = 1 << 0,      // Folder-based organization
    Feature_Tags = 1 << 1,             // Tag system
    Feature_Notes = 1 << 2,            // Notes for files
    Feature_Preview = 1 << 3,          // Preview images
    Feature_EnableDisable = 1 << 4,    // Enable/disable files
    Feature_Search = 1 << 5,           // Search functionality
    Feature_Sorting = 1 << 6,          // Custom sorting
    Feature_Bulk = 1 << 7              // Bulk operations
};

Q_DECLARE_FLAGS(ProjectFeatures, ProjectFeature)
Q_DECLARE_OPERATORS_FOR_FLAGS(ProjectFeatures)

// Strategy types for enable/disable behavior
enum StrategyType {
    Strategy_None,              // No enable/disable
    Strategy_Rename,            // Rename files (add/remove extension)
    Strategy_MoveToFolder,      // Move to disabled folder
    Strategy_Custom             // User-defined custom strategy
};

// Strategy configuration
struct StrategyConfig {
    StrategyType type;
    QString disabledFolder;     // For MoveToFolder strategy
    QString disabledExtension;  // For Rename strategy (e.g., ".disabled")
    QString customScript;       // For custom strategy (future)
    
    QJsonObject toJson() const;
    static StrategyConfig fromJson(const QJsonObject &json);
};

// Project Type definition
struct ProjectType {
    QString id;                 // Unique identifier (e.g., "file", "mod", "custom_1")
    QString name;               // Display name (e.g., "File Project", "Mod Project")
    QString description;        // Description
    QString icon;               // Icon identifier or emoji
    ProjectFeatures features;   // Available features
    StrategyConfig strategy;    // Enable/disable strategy
    bool isBuiltIn;            // Built-in types can't be deleted
    
    QJsonObject toJson() const;
    static ProjectType fromJson(const QJsonObject &json);
};

// Built-in project types
class ProjectTypeRegistry {
public:
    static ProjectTypeRegistry& instance();
    
    // Get all project types (built-in + custom)
    QVector<ProjectType> getAllTypes() const;
    
    // Get specific type
    ProjectType getType(const QString &id) const;
    
    // Add custom type
    bool addCustomType(const ProjectType &type);
    
    // Update custom type
    bool updateCustomType(const ProjectType &type);
    
    // Delete custom type
    bool deleteCustomType(const QString &id);
    
    // Load/save custom types
    bool loadCustomTypes();
    bool saveCustomTypes();
    
private:
    ProjectTypeRegistry();
    
    QVector<ProjectType> m_builtInTypes;
    QVector<ProjectType> m_customTypes;
    
    void initializeBuiltInTypes();
    QString getCustomTypesPath() const;
};

#endif // PROJECTTYPE_H
