// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <kwineffects.h>

#include <QColor>
#include <QHash>
#include <QRegion>
#include <QVector>

#include <chrono>

namespace KWin
{

class ShowDamageEffect : public Effect
{
    Q_OBJECT

public:
    ShowDamageEffect();

    void paintWindow(EffectWindow *w, int mask, QRegion region, WindowPaintData &data) override;
    void paintScreen(int mask, const QRegion &region, ScreenPaintData &data) override;
    void postPaintScreen() override;

    bool isActive() const override;

private Q_SLOTS:
    void toggle();

private:
    using RecordMap = QHash<EffectWindow *, QRegion>;

    struct TrailRecord {
        QRegion region;
        std::chrono::steady_clock::time_point time;
    };
    using Trail = QVector<TrailRecord>;

    void collectWindowDamage(EffectWindow *w, const QRegion &paintRegion);
    QRegion paintedRegion(const RecordMap &records, qreal scale) const;
    QRegion coveredRegion(EffectWindow *w, qreal scale, const EffectWindowList &order) const;
    static QRegion mapThroughTransform(const QRegion &region, const QPointF &origin, const QMatrix4x4 &matrix, qreal scale);
    void paintGL(const QMatrix4x4 &projection, qreal scale, const QRegion &region, const QColor &color);
    void paintQPainter(const QRegion &region, const QColor &color);
    void appendTrail(Trail &trail, const QRegion &region, std::chrono::steady_clock::time_point now);

    bool m_active = false;
    RecordMap m_clientRecords;
    RecordMap m_decoRecords;
    // Damage stays visible for m_fadeDuration and fades out, so a client that repaints
    // continuously does not make the overlay blink with the frame rate.
    Trail m_clientTrail;
    Trail m_decoTrail;
    std::chrono::milliseconds m_fadeDuration{250};
    QColor m_clientColor;
    QColor m_decoColor;
};

} // namespace KWin
