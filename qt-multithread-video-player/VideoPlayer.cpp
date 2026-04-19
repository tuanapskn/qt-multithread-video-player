#include "VideoPlayer.h" 
#include <QImage>
#include <QDebug>
#include <chrono>
namespace MOOP {
    VideoPlayer::VideoPlayer(QObject* parent)
        : QObject(parent) {
    }

    VideoPlayer::~VideoPlayer() {
        stop();
    }

    void VideoPlayer::loadVideo(const QString& filePath) {
        QMutexLocker locker(&m_mutex);
        m_filePath = filePath;
        m_videoCapture.open(filePath.toStdString());
        if (!m_videoCapture.isOpened()) {
            qDebug() << "Video dosyasi acilamadi:" << filePath;
        }
    }

    bool VideoPlayer::isLoaded() const {
        return m_videoCapture.isOpened();
    }

    bool VideoPlayer::isRunning() const {
        return m_isPlaying;
    }

    void VideoPlayer::start() {
        if (!isLoaded()) {
            qDebug() << "Video yuklenemedi.";
            return;
        }

        if (m_isPlaying) return;

        m_isPlaying = true;
        m_isPaused = false;
        m_stopRequested = false;

        m_thread = std::make_unique<std::thread>(&VideoPlayer::processVideo, this);
    }

    void VideoPlayer::pause() {
        if (m_isPlaying) {
            m_isPaused = true;
        }
    }

    void VideoPlayer::restart() {
        QMutexLocker locker(&m_mutex);
        m_videoCapture.set(cv::CAP_PROP_POS_FRAMES, 0);
        m_isPaused = false;
    }

    void VideoPlayer::stop() {
        m_isPlaying = false;
        m_stopRequested = true;
        if (m_thread && m_thread->joinable()) {
            m_thread->join();
        }
        emit videoStopped();
    }

    void VideoPlayer::processVideo() {
        while (!m_stopRequested && m_isPlaying) {
            if (m_isPaused) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }

            cv::Mat frame;
            {
                QMutexLocker locker(&m_mutex);
                if (!m_videoCapture.read(frame)) {
                    emit videoFinished();
                    break;
                }
            }

            if (!frame.empty()) {
                QImage image(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_BGR888);
                emit frameReady(image.copy());
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(33)); // ~30fps
        }

        m_isPlaying = false;
    }
} // namespace MOOP