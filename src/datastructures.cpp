#include "datastructures.h"

// Category implementation
QJsonObject Category::toJson() const
{
    QJsonObject obj;
    obj["id"] = id;
    obj["name"] = name;
    
    if (parent_id.has_value()) {
        obj["parent_id"] = parent_id.value();
    } else {
        obj["parent_id"] = QJsonValue::Null;
    }
    
    obj["expanded"] = expanded;
    
    return obj;
}

Category Category::fromJson(const QJsonObject &json)
{
    Category cat;
    cat.id = json["id"].toInteger();
    cat.name = json["name"].toString();
    
    if (json["parent_id"].isNull()) {
        cat.parent_id = std::nullopt;
    } else {
        cat.parent_id = json["parent_id"].toInteger();
    }
    
    cat.expanded = json["expanded"].toBool(false);
    
    return cat;
}

// TagMetadata implementation
QJsonObject TagMetadata::toJson() const
{
    QJsonObject obj;
    obj["name"] = name;
    obj["description"] = description;
    
    if (preview.has_value()) {
        obj["preview"] = preview.value();
    } else {
        obj["preview"] = QJsonValue::Null;
    }
    
    obj["mutually_exclusive"] = mutually_exclusive;
    
    return obj;
}

TagMetadata TagMetadata::fromJson(const QJsonObject &json)
{
    TagMetadata tm;
    tm.name = json["name"].toString();
    tm.description = json["description"].toString();
    
    if (json["preview"].isNull()) {
        tm.preview = std::nullopt;
    } else {
        tm.preview = json["preview"].toString();
    }
    
    tm.mutually_exclusive = json["mutually_exclusive"].toBool(false);
    
    return tm;
}

// Mod implementation
QJsonObject Mod::toJson() const
{
    QJsonObject obj;
    obj["id"] = id;
    obj["name"] = name;
    obj["category_id"] = category_id;
    obj["enabled"] = enabled;
    obj["notes"] = notes;
    
    if (preview.has_value()) {
        obj["preview"] = preview.value();
    } else {
        obj["preview"] = QJsonValue::Null;
    }
    
    QJsonArray tagsArray;
    for (const QString &tag : tags) {
        tagsArray.append(tag);
    }
    obj["tags"] = tagsArray;
    
    return obj;
}

Mod Mod::fromJson(const QJsonObject &json)
{
    Mod mod;
    mod.id = json["id"].toInteger();
    mod.name = json["name"].toString();
    mod.category_id = json["category_id"].toInteger();
    mod.enabled = json["enabled"].toBool(true);
    mod.notes = json["notes"].toString();
    
    if (json["preview"].isNull()) {
        mod.preview = std::nullopt;
    } else {
        mod.preview = json["preview"].toString();
    }
    
    QJsonArray tagsArray = json["tags"].toArray();
    for (const QJsonValue &val : tagsArray) {
        mod.tags.append(val.toString());
    }
    
    return mod;
}

// Project implementation
QJsonObject Project::toJson() const
{
    QJsonObject obj;
    obj["id"] = id;
    obj["name"] = name;
    obj["description"] = description;
    
    if (preview.has_value()) {
        obj["preview"] = preview.value();
    } else {
        obj["preview"] = QJsonValue::Null;
    }
    
    obj["projectTypeId"] = projectTypeId;
    obj["root_folder"] = root_folder;
    
    return obj;
}

Project Project::fromJson(const QJsonObject &json)
{
    Project proj;
    proj.id = json["id"].toInteger();
    proj.name = json["name"].toString();
    proj.description = json["description"].toString();
    
    if (json["preview"].isNull()) {
        proj.preview = std::nullopt;
    } else {
        proj.preview = json["preview"].toString();
    }
    
    proj.projectTypeId = json["projectTypeId"].toString("file");
    proj.root_folder = json["root_folder"].toString();
    
    return proj;
}

// Database implementation
QJsonObject Database::toJson() const
{
    QJsonObject obj;
    obj["root_folder"] = root_folder;
    obj["disabled_folder"] = disabled_folder;
    obj["mod_strategy"] = mod_strategy;
    obj["projectTypeId"] = projectTypeId;
    
    QJsonArray catsArray;
    for (const Category &cat : categories) {
        catsArray.append(cat.toJson());
    }
    obj["categories"] = catsArray;
    
    QJsonArray modsArray;
    for (const Mod &mod : mods) {
        modsArray.append(mod.toJson());
    }
    obj["mods"] = modsArray;
    
    QJsonArray tagsArray;
    for (const QString &tag : tags) {
        tagsArray.append(tag);
    }
    obj["tags"] = tagsArray;
    
    QJsonArray tagMetaArray;
    for (const TagMetadata &tm : tag_metadata) {
        tagMetaArray.append(tm.toJson());
    }
    obj["tag_metadata"] = tagMetaArray;
    
    return obj;
}

Database Database::fromJson(const QJsonObject &json)
{
    Database db;
    db.root_folder = json["root_folder"].toString();
    db.disabled_folder = json["disabled_folder"].toString("_Disabled");
    db.mod_strategy = json["mod_strategy"].toString();
    db.projectTypeId = json["projectTypeId"].toString("file");
    
    QJsonArray catsArray = json["categories"].toArray();
    for (const QJsonValue &val : catsArray) {
        db.categories.append(Category::fromJson(val.toObject()));
    }
    
    QJsonArray modsArray = json["mods"].toArray();
    for (const QJsonValue &val : modsArray) {
        db.mods.append(Mod::fromJson(val.toObject()));
    }
    
    QJsonArray tagsArray = json["tags"].toArray();
    for (const QJsonValue &val : tagsArray) {
        db.tags.append(val.toString());
    }
    
    QJsonArray tagMetaArray = json["tag_metadata"].toArray();
    for (const QJsonValue &val : tagMetaArray) {
        db.tag_metadata.append(TagMetadata::fromJson(val.toObject()));
    }
    
    return db;
}
