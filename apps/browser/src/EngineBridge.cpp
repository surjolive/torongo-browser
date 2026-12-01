#include "EngineBridge.h"

#include <QSysInfo>
#include <QUrl>
#include <QUrlQuery>

EngineBridge::EngineBridge(QObject *parent)
    : QObject(parent)
{
    Tab tab;
    tab.title = QStringLiteral("New Tab");
    tab.url = QStringLiteral("torongo://newtab");
    tab.history = {tab.url};
    tab.historyIndex = 0;
    m_tabs.append(tab);
}

QString EngineBridge::applicationName() const
{
    return QStringLiteral("TORONGO BROWSER");
}

QString EngineBridge::tagLine() const
{
    return QStringLiteral("Browse Freely. Search Independently.");
}

QString EngineBridge::engineName() const
{
    return QStringLiteral("TORONGO ENGINE");
}

QString EngineBridge::platformName() const
{
    return QSysInfo::prettyProductName();
}

QString EngineBridge::activeWebUrl() const
{
    if (m_tabs.isEmpty())
        return QStringLiteral("about:blank");

    const QString url = activeTab().url;
    if (url.startsWith(QStringLiteral("http://"), Qt::CaseInsensitive)
        || url.startsWith(QStringLiteral("https://"), Qt::CaseInsensitive))
        return url;
    if (url.startsWith(QStringLiteral("torongo://search"), Qt::CaseInsensitive)) {
        const QUrl torongoUrl(url);
        const QString query = QUrlQuery(torongoUrl).queryItemValue(QStringLiteral("q")).replace(QLatin1Char('+'), QLatin1Char(' '));
        return QStringLiteral("http://127.0.0.1:3001/?q=") + QUrl::toPercentEncoding(query);
    }
    return QStringLiteral("about:blank");
}

QStringList EngineBridge::tabTitles() const
{
    QStringList titles;
    for (const Tab &tab : m_tabs)
        titles.append(tab.title);
    return titles;
}

QString EngineBridge::activeUrl() const
{
    if (m_tabs.isEmpty())
        return {};
    return activeTab().url;
}

int EngineBridge::activeTabIndex() const
{
    return m_activeTab;
}

bool EngineBridge::canGoBack() const
{
    if (m_tabs.isEmpty())
        return false;
    return activeTab().historyIndex > 0;
}

bool EngineBridge::canGoForward() const
{
    if (m_tabs.isEmpty())
        return false;
    const Tab &tab = activeTab();
    return tab.historyIndex >= 0 && tab.historyIndex + 1 < tab.history.size();
}

void EngineBridge::addTab()
{
    Tab tab;
    tab.title = QStringLiteral("New Tab");
    tab.url = QStringLiteral("torongo://newtab");
    tab.history = {tab.url};
    tab.historyIndex = 0;
    m_tabs.append(tab);
    m_activeTab = m_tabs.size() - 1;
    emit tabsChanged();
    emit activeTabChanged();
}

void EngineBridge::closeActiveTab()
{
    if (m_tabs.isEmpty())
        return;
    m_tabs.removeAt(m_activeTab);
    if (m_tabs.isEmpty())
        addTab();
    else if (m_activeTab >= m_tabs.size())
        m_activeTab = m_tabs.size() - 1;
    emit tabsChanged();
    emit activeTabChanged();
}

void EngineBridge::activateTab(int index)
{
    if (index < 0 || index >= m_tabs.size())
        return;
    m_activeTab = index;
    emit activeTabChanged();
}

QString EngineBridge::normalizeAddress(const QString &address)
{
    const QString trimmed = address.trimmed();
    if (trimmed.isEmpty())
        return QStringLiteral("torongo://newtab");
    if (trimmed.startsWith(QStringLiteral("http://"), Qt::CaseInsensitive)
        || trimmed.startsWith(QStringLiteral("https://"), Qt::CaseInsensitive)
        || trimmed.startsWith(QStringLiteral("torongo://"), Qt::CaseInsensitive))
        return trimmed;
    if (trimmed.contains(QLatin1Char('.')) || trimmed.startsWith(QStringLiteral("localhost"), Qt::CaseInsensitive))
        return QStringLiteral("https://") + trimmed;
    QString query = QUrl::toPercentEncoding(trimmed);
    query.replace(QStringLiteral("%20"), QStringLiteral("+"));
    return QStringLiteral("torongo://search?q=") + query;
}

void EngineBridge::navigate(const QString &address)
{
    if (m_tabs.isEmpty())
        return;
    const QString url = normalizeAddress(address);
    Tab &tab = activeTab();
    addHistoryEntry(tab, url);
    tab.url = url;
    tab.title = url.startsWith(QStringLiteral("torongo://search"))
                    ? QStringLiteral("TORONGO Search")
                    : url;

    emit activeTabChanged();
}

void EngineBridge::goBack()
{
    if (!canGoBack())
        return;
    Tab &tab = activeTab();
    tab.historyIndex -= 1;
    tab.url = tab.history.at(tab.historyIndex);
    emit activeTabChanged();
}

void EngineBridge::goForward()
{
    if (!canGoForward())
        return;
    Tab &tab = activeTab();
    tab.historyIndex += 1;
    tab.url = tab.history.at(tab.historyIndex);
    emit activeTabChanged();
}

void EngineBridge::reload()
{
    if (!m_tabs.isEmpty())
        emit activeTabChanged();
}

EngineBridge::Tab &EngineBridge::activeTab()
{
    return m_tabs[m_activeTab];
}

const EngineBridge::Tab &EngineBridge::activeTab() const
{
    return m_tabs[m_activeTab];
}

void EngineBridge::addHistoryEntry(Tab &tab, const QString &url)
{
    if (tab.historyIndex + 1 < tab.history.size())
        tab.history.erase(tab.history.begin() + tab.historyIndex + 1, tab.history.end());
    if (tab.history.isEmpty() || tab.history.at(tab.historyIndex) != url)
        tab.history.append(url);
    tab.historyIndex = tab.history.size() - 1;
}
