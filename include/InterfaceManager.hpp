
#pragma once

#include <QObject>

#include "VideoRenderStrategy.hpp"

namespace VideoMarkerDemo {

enum class InterfaceType: uint8_t
{
    GSTREAMER_INTERFACE,
    QT_VIDEO_SINK_INTERFACE
};

class VideoRenderStrategy;
class QQmlApplicationEngine;

class InterfaceManager final : public QObject
{
    Q_OBJECT
public:
    static InterfaceManager* getInstance();

    InterfaceManager(const InterfaceManager&) = delete;
    InterfaceManager& operator=(const InterfaceManager&) = delete;

    InterfaceManager(InterfaceManager&&) = delete;
    InterfaceManager& operator=(InterfaceManager&&) = delete;

    inline void setApplicationEngine(QQmlApplicationEngine* engine)
    {
        m_engine = engine;
    }

public slots:
    void setVideoRenderStrategy(InterfaceType iface);

private:
    InterfaceManager(QObject* parent = nullptr);

private:
    static std::unique_ptr <InterfaceManager> m_instance;
    std::shared_ptr <VideoRenderStrategy> m_videoStrategy;
    QQmlApplicationEngine* m_engine;
};
}
