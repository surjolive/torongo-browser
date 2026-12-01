#include "EngineBridge.h"

#include <QCoreApplication>

#include <cstdlib>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    EngineBridge bridge;

    if (bridge.applicationName() != QStringLiteral("TORONGO BROWSER"))
        return EXIT_FAILURE;
    if (bridge.engineName() != QStringLiteral("TORONGO ENGINE"))
        return EXIT_FAILURE;
    if (bridge.tagLine() != QStringLiteral("Browse Freely. Search Independently."))
        return EXIT_FAILURE;
    if (bridge.platformName().isEmpty())
        return EXIT_FAILURE;
    if (bridge.tabTitles().size() != 1)
        return EXIT_FAILURE;
    if (bridge.normalizeAddress(QStringLiteral("example.com")) != QStringLiteral("https://example.com"))
        return EXIT_FAILURE;
    if (bridge.normalizeAddress(QStringLiteral("hello world")) != QStringLiteral("torongo://search?q=hello+world"))
        return EXIT_FAILURE;

    bridge.addTab();
    if (bridge.tabTitles().size() != 2 || bridge.activeTabIndex() != 1)
        return EXIT_FAILURE;
    bridge.navigate(QStringLiteral("example.com"));
    if (bridge.activeUrl() != QStringLiteral("https://example.com"))
        return EXIT_FAILURE;
    if (bridge.activeWebUrl() != QStringLiteral("https://example.com"))
        return EXIT_FAILURE;

    bridge.navigate(QStringLiteral("https://www.youtube.com"));
    if (bridge.activeWebUrl() != QStringLiteral("https://www.youtube.com"))
        return EXIT_FAILURE;

    bridge.navigate(QStringLiteral("hello world"));
    if (bridge.activeWebUrl() != QStringLiteral("http://127.0.0.1:3001/?q=hello%20world"))
        return EXIT_FAILURE;
    if (!bridge.canGoBack())
        return EXIT_FAILURE;

    bridge.goBack();
    if (bridge.activeUrl() != QStringLiteral("https://www.youtube.com"))
        return EXIT_FAILURE;
    if (!bridge.canGoForward())
        return EXIT_FAILURE;

    bridge.goBack();
    if (bridge.activeUrl() != QStringLiteral("https://example.com"))
        return EXIT_FAILURE;

    bridge.closeActiveTab();
    if (bridge.tabTitles().size() != 1)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
