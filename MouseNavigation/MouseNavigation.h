// SPDX-License-Identifier: GPL-2.0-only
#pragma once

#include <ccStdPluginInterface.h>

class MouseNavigation final : public QObject, public ccStdPluginInterface
{
    Q_OBJECT
    Q_INTERFACES(ccPluginInterface ccStdPluginInterface)
    Q_PLUGIN_METADATA(IID "local.cloudcompare.plugin.MouseNavigation" FILE "info.json")

public:
    MouseNavigation();
    QList<QAction*> getActions() override;
    void stop() override;

protected:
    bool eventFilter(QObject* receiver, QEvent* event) override;

private:
    QAction* placeholder = nullptr;
    const QEvent* forwarded = nullptr;
};
