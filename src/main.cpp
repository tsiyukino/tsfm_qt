#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>
#include "projectmanager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    
    // Don't set organization name - AppDataLocation will be just AppData/Roaming/TSFM
    app.setApplicationName("TSFM");
    
    QQmlApplicationEngine engine;
    
    // Print QML errors to console
    QObject::connect(&engine, &QQmlApplicationEngine::warnings,
                     [](const QList<QQmlError> &warnings) {
                         for (const QQmlError &warning : warnings) {
                             qWarning() << "QML Warning:" << warning.toString();
                         }
                     });
    
    ProjectManager projectManager;
    engine.rootContext()->setContextProperty("projectManager", &projectManager);
    
    const QUrl url(QStringLiteral("qrc:/qt/qml/TSFM/qml/main.qml"));
    
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreated,
        &app, [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl) {
                qCritical() << "Failed to load QML file:" << url;
                QCoreApplication::exit(-1);
            } else if (obj) {
                qDebug() << "QML loaded successfully";
            }
        },
        Qt::QueuedConnection);
    
    qDebug() << "Loading QML from:" << url;
    engine.load(url);
    
    if (engine.rootObjects().isEmpty()) {
        qCritical() << "No root objects created!";
        return -1;
    }
    
    projectManager.loadProjects();
    
    return app.exec();
}
