#ifndef PROJECTTYPE_H
#define PROJECTTYPE_H

#include <QString>
#include <QVector>
#include <QJsonObject>

enum ProjectFeature {
    Feature_Categories = 1 << 0,
    Feature_Tags = 1 << 1,
    Feature_Notes = 1 << 2,
    Feature_Preview = 1 << 3,
    Feature_EnableDisable = 1 << 4,
    Feature_Search = 1 << 5,
    Feature_Sorting = 1 << 6,
    Feature_Bulk = 1 << 7
};

Q_DECLARE_FLAGS(ProjectFeatures, ProjectFeature)
Q_DECLARE_OPERATORS_FOR_FLAGS(ProjectFeatures)

enum StrategyType {
    Strategy_None,
    Strategy_Rename,
    Strategy_MoveToFolder,
    Strategy_Custom
};

struct StrategyConfig {
    StrategyType type;
    QString disabledFolder;
    QString disabledExtension;
    QString customScript;
    
    QJsonObject toJson() const;
    static StrategyConfig fromJson(const QJsonObject &json);
};

struct ProjectType {
    QString id;
    QString name;
    QString description;
    QString icon;
    ProjectFeatures features;
    StrategyConfig strategy;
    bool isBuiltIn;
    
    QJsonObject toJson() const;
    static ProjectType fromJson(const QJsonObject &json);
};

class ProjectTypeRegistry {
public:
    static ProjectTypeRegistry& instance();
    
    QVector<ProjectType> getAllTypes() const;
    ProjectType getType(const QString &id) const;
    bool addCustomType(const ProjectType &type);
    bool updateCustomType(const ProjectType &type);
    bool deleteCustomType(const QString &id);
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
