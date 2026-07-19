
#pragma once

#include <memory>

#include <QObject>
#include <QThread>
#include <QQuickImageProvider>

#include "VideoRenderStrategy.hpp"

#include <gst/gst.h>
#include <gst/app/gstappsink.h>

namespace VideoMarkerDemo {

class QQmlApplicationEngine;

class VideoRunThread : public QObject
{
public:
    VideoRunThread(GstElement* pipeline = nullptr);
    void setPipeLine(GstElement* pipeline);
    void runVideo();

private:
    GstElement* m_pipeLine;
};

class VideoRenderer final : public QQuickImageProvider
{
public:
    QImage requestImage(const QString& id, QSize* size, const QSize& size) override;

private:
    QByteArray m_buffer;
};

class GStreamerStrategy final : public VideoRenderStrategy
{
public:
    GStreamerStrategy(QObject* parent = nullptr);
    ~GStreamerStrategy();
    void renderVideo() override;

private:
    static GstFlowReturn onVideoFrameReceived(GstAppSink* appSink, gpointer user);

private:
    GstElement* m_pipeLine;
    GstElement* m_appSink;
    std::unique_ptr <QThread> m_videoThread;
    std::unique_ptr <VideoRunThread> m_vidRunThread;
};
}