#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <QObject>
#include <QImage>
#include <QMutex>
#include <atomic>
#include <thread>
#include <opencv2/opencv.hpp>

namespace MOOP {

    class VideoPlayer : public QObject {
        Q_OBJECT

    public:
        explicit VideoPlayer(QObject* parent = nullptr);
        ~VideoPlayer();

        void loadVideo(const QString& filePath);
        void start();
        void pause();
        void restart();
        void stop();

        bool isLoaded() const;
        bool isRunning() const;

    signals:
        void frameReady(const QImage& frame);
        void videoFinished();
        void videoStopped();

    private:
        void processVideo();

        mutable QMutex m_mutex;
        std::atomic<bool> m_isPlaying{ false };
        std::atomic<bool> m_isPaused{ false };
        std::atomic<bool> m_stopRequested{ false };
        std::unique_ptr<std::thread> m_thread;

        cv::VideoCapture m_videoCapture;
        QString m_filePath;
    };

} // namespace MOOP

#endif // VIDEOPLAYER_H
