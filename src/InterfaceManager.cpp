
#include "InterfaceManager.hpp"

#include "GStreamerStrategy.hpp"
#include "QtVideoSinkStrategy.hpp"

#include <QQmlApplicationEngine>

namespace VideoMarkerDemo {

std::unique_ptr <InterfaceManager> InterfaceManager::m_instance = nullptr;

InterfaceManager::InterfaceManager (QObject* parent)
    : QObject(parent)
{}

InterfaceManager* InterfaceManager::getInstance()
{
    if (!m_instance)
    {
        m_instance.reset(new InterfaceManager);
    }

    return m_instance.get();
}

void InterfaceManager::setVideoRenderStrategy(InterfaceType iface)
{
    switch (iface)
    {
    case InterfaceType::GSTREAMER_INTERFACE:
        m_videoStrategy = std::make_shared <VideoMarkerDemo::GStreamerStrategy>();
        if (m_engine)
        {
        }
        break;

    case InterfaceType::QT_VIDEO_SINK_INTERFACE:
        break;

    default:
        break;
    }
    m_videoStrategy->renderVideo();
}
}
