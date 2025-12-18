#ifndef DATASTRUCTURES_H
#define DATASTRUCTURES_H

#include <QString>
#include <QVector>
#include <QJsonObject>
#include <QJsonArray>
#include <optional>

// Category structure
struct Category {
    qint64 id;
    QString name;
    std::optional<qint64> parent_id;
    bool expanded;

    // Convert to/from JSON
    QJsonObject toJson() const;
    static Category fromJson(const QJsonObject &json);
};

// Tag Metadata structure
struct TagMetadata {
    QString name;
    QString description;
    std::optional<QString> preview;
    bool mutually_exclusive;

    QJsonObject toJson() const;
    static TagMetadata fromJson(const QJsonObject &json);
};

// Mod/File structure (keeping "Mod" name for compatibility)
struct Mod {
    qint64 id;
    QString name;
    qint64 category_id;
    bool enabled;
    QString notes;
    std::optional<QString> preview;
    QVector<QString> tags;

    QJsonObject toJson() const;
    static Mod fromJson(const QJsonObject &json);
};

// Project structure (formerly Game)
struct Project {
    qint64 id;
    QString name;
    QString description;
    std::optional<QString> preview;
    QString projectTypeId;  // References ProjectType id (default: "file")
    QString root_folder;    // Root folder path for this project

    QJsonObject toJson() const;
    static Project fromJson(const QJsonObject &json);
};

// For backward compatibility
using Game = Project;

// Database structure
struct Database {
    QString root_folder;
    QString disabled_folder;
    QString mod_strategy;      // Deprecated - kept for backward compatibility
    QString projectTypeId;     // Project type for this database (default: "file")
    QVector<Category> categories;
    QVector<Mod> mods;
    QVector<QString> tags;
    QVector<TagMetadata> tag_metadata;

    QJsonObject toJson() const;
    static Database fromJson(const QJsonObject &json);
};

#endif // DATASTRUCTURES_H
