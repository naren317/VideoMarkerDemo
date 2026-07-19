
#pragma once

#include <QObject>

namespace VideoMarkerDemo {

class VideoRenderStrategy : public QObject
{
public:
    explicit VideoRenderStrategy(QObject* parent = nullptr) : QObject(parent){}
    virtual void renderVideo() = 0;
    virtual ~VideoRenderStrategy() = default;
};
}
