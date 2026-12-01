#include "EngineBridge.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDir>
#include <QUrl>
#include <QtWebEngineQuick/qtwebenginequickglobal.h>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Torongo Browser"));
    app.setApplicationDisplayName(QStringLiteral("TORONGO"));
    app.setOrganizationName(QStringLiteral("Surjo Live"));
    app.setOrganizationDomain(QStringLiteral("surjo.live"));
    app.setApplicationVersion(QStringLiteral("0.1.0"));

    QtWebEngineQuick::initialize();

    EngineBridge engineBridge;
    QQmlApplicationEngine qmlEngine;
    qmlEngine.rootContext()->setContextProperty(QStringLiteral("engineBridge"), &engineBridge);

    QObject::connect(
        &qmlEngine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() {
            qWarning("TORONGO: QML object creation failed");
            QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);

    QObject::connect(
        &qmlEngine,
        &QQmlEngine::warnings,
        &app,
        [](const QList<QQmlError> &warnings) {
            for (const QQmlError &warning : warnings)
                qWarning().noquote() << warning.toString();
        });

    qmlEngine.loadFromModule("Torongo", "Main");

    if (qmlEngine.rootObjects().isEmpty()) {
        const QString sourceFallback = QDir::cleanPath(
            QCoreApplication::applicationDirPath()
            + QStringLiteral("/../../../apps/browser/qml/Main.qml"));
        qWarning().noquote() << "TORONGO: loading QML source fallback:" << sourceFallback;
        qmlEngine.load(QUrl::fromLocalFile(sourceFallback));
    }

    if (qmlEngine.rootObjects().isEmpty()) {
        qWarning("TORONGO: no QML root object was created");
        return -1;
    }

    return app.exec();
}
