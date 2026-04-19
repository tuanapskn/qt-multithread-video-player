#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <memory>
#include "VideoPlayer.h"

namespace MOOP {

    class MainWindow : public QMainWindow {
        Q_OBJECT

    public:
        explicit MainWindow(QWidget* parent = nullptr);
        ~MainWindow();

    private slots:
        void openFile(int index);
        void updateFrame(int index, const QImage& frame);
        void markFinished(int index);
        void startAll();
        void pauseAll();

    private:
        void setupUI();

        QGridLayout* m_layout;

        struct VideoControls {
            QLabel* videoLabel;
            QLabel* fileNameLabel;
            QPushButton* openButton;
            QPushButton* startButton;
            QPushButton* pauseButton;
            QPushButton* restartButton;
        };

        std::vector<std::unique_ptr<VideoPlayer>> m_players;
        std::vector<VideoControls> m_controls;

        QPushButton* m_startAllButton;
        QPushButton* m_pauseAllButton;
    };

} // namespace MOOP

#endif // MAINWINDOW_H
