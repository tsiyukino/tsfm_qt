#ifndef DATASTRUCTURES_H
#define DATASTRUCTURES_H

#include <QString>
#include <QVector>
#include <QJsonObject>
#include <QJsonArray>
#include <optional>

struct Category {
    qint64 id;
    QString name;
    std::optional<qint64> parent_id;
    bool expanded;

    QJsonObject toJson() const;
    static Category fromJson(const QJsonObject &json);
};

struct TagMetadata {
    QString name;
    QString description;
    std::optional<QString> preview;
    bool mutually_exclusive;

    QJsonObject toJson() const;
    static TagMetadata fromJson(const QJsonObject &json);
};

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

struct Project {
    qint64 id;
    QString name;
    QString description;
    std::optional<QString> preview;
    QString projectTypeId;
    QString root_folder;

    QJsonObject toJson() const;
    static Project fromJson(const QJsonObject &json);
};

using Game = Project;

struct Database {
    QString root_folder;
    QString disabled_folder;
    QString mod_strategy;
    QString projectTypeId;
    QVector<Category> categories;
    QVector<Mod> mods;
    QVector<QString> tags;
    QVector<TagMetadata> tag_metadata;

    QJsonObject toJson() const;
    static Database fromJson(const QJsonObject &json);
};

#endif // DATASTRUCTURES_H
