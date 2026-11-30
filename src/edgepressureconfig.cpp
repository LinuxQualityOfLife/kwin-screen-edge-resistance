// SPDX-License-Identifier: GPL-2.0-or-later

#include "settings.h"

#include <KCModule>
#include <KConfigGroup>
#include <KPluginFactory>
#include <KSharedConfig>
#include <QCheckBox>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>

class EdgePressureConfig : public KCModule
{
    Q_OBJECT

public:
    EdgePressureConfig(QObject *parent, const KPluginMetaData &data)
        : KCModule(parent, data)
        , m_config(KSharedConfig::openConfig(QStringLiteral("kwinrc")), EdgeResistance::configGroup)
    {
        auto *layout = new QVBoxLayout(widget());
        auto *instructions = new QLabel(tr("Assign actions in System Settings → Screen Edges."), widget());
        instructions->setWordWrap(true);
        layout->addWidget(instructions);

        auto *distanceLayout = new QFormLayout;
        m_distance = new QSpinBox(widget());
        m_distance->setObjectName(QStringLiteral("PressureDistance"));
        m_distance->setRange(0, EdgeResistance::maxPressureDistance);
        m_distance->setSingleStep(10);
        m_distance->setSuffix(tr(" px"));
        m_distance->setSpecialValueText(tr("Use Screen Edges setting"));
        m_distance->setToolTip(tr("How much farther to move the pointer after reaching the edge."));
        distanceLayout->addRow(tr("Push distance"), m_distance);
        layout->addLayout(distanceLayout);
        connect(m_distance, &QSpinBox::valueChanged, this, &EdgePressureConfig::updateState);

        auto *actions = new QGroupBox(tr("Screen edge actions"), widget());
        auto *panels = new QGroupBox(tr("Auto-hide panels and taskbars"), widget());
        auto *actionGrid = new QGridLayout(actions);
        auto *panelGrid = new QGridLayout(panels);
        for (size_t i = 0; i < m_checks.size(); ++i) {
            const bool isPanel = i >= 8;
            const int position = isPanel ? i - 8 : i;
            auto *check = new QCheckBox(tr(EdgeResistance::settings[i].label), isPanel ? panels : actions);
            check->setObjectName(QString::fromLatin1(EdgeResistance::settings[i].key));
            (isPanel ? panelGrid : actionGrid)->addWidget(check, position / 2, position % 2);
            connect(check, &QCheckBox::toggled, this, &EdgePressureConfig::updateState);
            m_checks[i] = check;
        }
        layout->addWidget(actions);
        layout->addWidget(panels);
    }

    void load() override
    {
        KCModule::load();
        m_config.config()->reparseConfiguration();
        m_distance->setValue(m_config.readEntry(EdgeResistance::pressureDistanceKey, 0));
        m_savedDistance = m_distance->value();
        for (size_t i = 0; i < m_checks.size(); ++i) {
            const auto &setting = EdgeResistance::settings[i];
            m_saved[i] = m_config.readEntry(setting.key, setting.enabledByDefault);
            m_checks[i]->setChecked(m_saved[i]);
        }
        updateState();
    }

    void save() override
    {
        m_savedDistance = m_distance->value();
        m_config.writeEntry(EdgeResistance::pressureDistanceKey, m_savedDistance);
        for (size_t i = 0; i < m_checks.size(); ++i) {
            m_saved[i] = m_checks[i]->isChecked();
            m_config.writeEntry(EdgeResistance::settings[i].key, m_saved[i]);
        }
        m_config.sync();
        auto notify = QDBusMessage::createMethodCall(QStringLiteral("org.kde.KWin"), QStringLiteral("/Effects"),
                                                     QStringLiteral("org.kde.kwin.Effects"), QStringLiteral("reconfigureEffect"));
        notify << QStringLiteral("bottomedgeresistance");
        QDBusConnection::sessionBus().send(notify);
        KCModule::save();
        updateState();
    }

    void defaults() override
    {
        m_distance->setValue(0);
        for (size_t i = 0; i < m_checks.size(); ++i) {
            m_checks[i]->setChecked(EdgeResistance::settings[i].enabledByDefault);
        }
        updateState();
    }

private:
    void updateState()
    {
        bool changed = m_distance->value() != m_savedDistance;
        bool isDefault = m_distance->value() == 0;
        for (size_t i = 0; i < m_checks.size(); ++i) {
            if (!m_checks[i]) {
                continue;
            }
            const bool checked = m_checks[i]->isChecked();
            changed |= checked != m_saved[i];
            isDefault &= checked == EdgeResistance::settings[i].enabledByDefault;
        }
        setNeedsSave(changed);
        setRepresentsDefaults(isDefault);
    }

    KConfigGroup m_config;
    QSpinBox *m_distance;
    int m_savedDistance = 0;
    std::array<QCheckBox *, EdgeResistance::settings.size()> m_checks{};
    std::array<bool, EdgeResistance::settings.size()> m_saved{};
};

K_PLUGIN_CLASS(EdgePressureConfig)

#include "edgepressureconfig.moc"
