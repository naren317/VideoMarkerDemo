
#include "GStreamerStrategy.hpp"

#include <string_view>

#include <QQmlApplicationEngine>

namespace VideoMarkerDemo {

constexpr std::string_view PIPELINE = "v4l2src device=/dev/video0 ! decodebin ! videoconvert ! video/x-raw, format=BGRA ! appsink name=appSink emit-signals=true sync=false";


VideoRunThread::VideoRunThread(GstElement* pipeline)
    : m_pipeLine(pipeline)
{}

void VideoRunThread::setPipeLine(GstElement* pipeline)
{
    m_pipeLine = pipeline;
}

void VideoRunThread::runVideo()
{
    gst_element_set_state(m_pipeLine, GST_STATE_PLAYING);
    GMainLoop* loop = g_main_loop_new(nullptr, false);
    g_main_loop_run(loop);

    gst_element_set_state(m_pipeLine, GST_STATE_NULL);
    gst_object_unref(m_pipeLine);
}

QImage VideoRenderer::requestImage(const QString& id, QSize* size, const QSize& size)
{

}

GStreamerStrategy::GStreamerStrategy(QObject* parent)
    : VideoRenderStrategy(parent)
{
    int argc = 1;
    char* argv[] = {"\0"};

    gst_init(&argc, &argv);

    GstElement* m_pipeLine = gst_parse_launch(PIPELINE.data(), nullptr);
    GstElement* m_appSink = gst_bin_get_by_name(GST_BIN(m_pipeLine), "appsink");

    g_signal_connect(m_appSink, "new-sample", G_CALLBACK(GStreamerStrategy::onVideoFrameReceived), this);
    g_object_unref(m_appSink);
}

GStreamerStrategy::~GStreamerStrategy()
{
    if (m_videoThread->isRunning())
    {
        m_videoThread->exit(EXIT_SUCCESS);
    }

    gst_element_set_state(m_pipeLine, GST_STATE_NULL);
    gst_object_unref(m_pipeLine);
}

void GStreamerStrategy::renderVideo()
{
    m_videoThread.reset(new QThread);
    m_vidRunThread.reset(new VideoRunThread);

    m_videoThread->moveToThread(m_videoThread.get());

    connect(m_videoThread.get(), &QThread::started,
            [this]
            {
                m_vidRunThread->runVideo();
            });

    m_videoThread->start();
}

GstFlowReturn GStreamerStrategy::onVideoFrameReceived(GstAppSink* appSink, gpointer user)
{
    GstSample* sample = gst_app_sink_pull_sample(appSink);
    GstBuffer* buffer = gst_sample_get_buffer(sample);

    GstCaps* caps = gst_sample_get_caps(sample);
}

}
