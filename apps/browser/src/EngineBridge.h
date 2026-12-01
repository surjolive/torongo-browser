#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

class EngineBridge final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString applicationName READ applicationName CONSTANT)
    Q_PROPERTY(QString tagLine READ tagLine CONSTANT)
    Q_PROPERTY(QString engineName READ engineName CONSTANT)
    Q_PROPERTY(QString platformName READ platformName CONSTANT)
    Q_PROPERTY(QStringList tabTitles READ tabTitles NOTIFY tabsChanged)
    Q_PROPERTY(QString activeUrl READ activeUrl NOTIFY activeTabChanged)
    Q_PROPERTY(QString activeWebUrl READ activeWebUrl NOTIFY activeTabChanged)
    Q_PROPERTY(int activeTabIndex READ activeTabIndex NOTIFY activeTabChanged)
    Q_PROPERTY(bool canGoBack READ canGoBack NOTIFY activeTabChanged)
    Q_PROPERTY(bool canGoForward READ canGoForward NOTIFY activeTabChanged)

public:
    explicit EngineBridge(QObject *parent = nullptr);

    [[nodiscard]] QString applicationName() const;
    [[nodiscard]] QString tagLine() const;
    [[nodiscard]] QString engineName() const;
    [[nodiscard]] QString platformName() const;

    [[nodiscard]] QStringList tabTitles() const;
    [[nodiscard]] QString activeUrl() const;
    [[nodiscard]] QString activeWebUrl() const;
    [[nodiscard]] int activeTabIndex() const;
    [[nodiscard]] bool canGoBack() const;
    [[nodiscard]] bool canGoForward() const;

    Q_INVOKABLE void addTab();
    Q_INVOKABLE void closeActiveTab();
    Q_INVOKABLE void activateTab(int index);
    Q_INVOKABLE void navigate(const QString &address);
    Q_INVOKABLE void goBack();
    Q_INVOKABLE void goForward();
    Q_INVOKABLE void reload();
    Q_INVOKABLE static QString normalizeAddress(const QString &address);

signals:
    void tabsChanged();
    void activeTabChanged();

private:
    struct Tab {
        QString title;
        QString url;
        QStringList history;
        int historyIndex = -1;
    };

    QList<Tab> m_tabs;
    int m_activeTab = 0;

    Tab &activeTab();
    const Tab &activeTab() const;
    void addHistoryEntry(Tab &tab, const QString &url);
};
