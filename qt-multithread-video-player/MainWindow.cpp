#include "MainWindow.h"
#include <QFileDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>

namespace MOOP {

    MainWindow::MainWindow(QWidget* parent)
        : QMainWindow(parent), m_layout(new QGridLayout) {
        setupUI();
    }

    MainWindow::~MainWindow() {
        for (auto& player : m_players) {
            player->stop();
        }
    }

    void MainWindow::setupUI() {
        QWidget* centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);

        m_players.resize(4);
        m_controls.resize(4);

        for (int i = 0; i < 4; ++i) {
            m_players[i] = std::make_unique<VideoPlayer>();

            QLabel* videoLabel = new QLabel("Video yok", this);
            videoLabel->setFixedSize(320, 240);
            videoLabel->setStyleSheet("background-color: black;");

            QLabel* fileNameLabel = new QLabel("Dosya: Yok", this);

            QPushButton* openButton = new QPushButton("Dosya Ac", this);
            QPushButton* startButton = new QPushButton("Baslat", this);
            QPushButton* pauseButton = new QPushButton("Duraklat", this);
            QPushButton* restartButton = new QPushButton("Yeniden Baslat", this);

            connect(openButton, &QPushButton::clicked, [=]() { openFile(i); });
            connect(startButton, &QPushButton::clicked, [=]() { m_players[i]->start(); });
            connect(pauseButton, &QPushButton::clicked, [=]() { m_players[i]->pause(); });
            connect(restartButton, &QPushButton::clicked, [=]() { m_players[i]->restart(); });

            connect(m_players[i].get(), &VideoPlayer::frameReady, this, [=](const QImage& frame) {
                updateFrame(i, frame);
                });
            connect(m_players[i].get(), &VideoPlayer::videoFinished, this, [=]() {
                markFinished(i);
                });

            m_controls[i] = { videoLabel, fileNameLabel, openButton, startButton, pauseButton, restartButton };

            QVBoxLayout* layout = new QVBoxLayout;
            layout->addWidget(videoLabel);
            layout->addWidget(fileNameLabel);
            layout->addWidget(openButton);
            layout->addWidget(startButton);
            layout->addWidget(pauseButton);
            layout->addWidget(restartButton);

            m_layout->addLayout(layout, i / 2, i % 2);
        }

        m_startAllButton = new QPushButton("Tumunu Baslat", this);
        m_pauseAllButton = new QPushButton("Tumunu Duraklat", this);

        connect(m_startAllButton, &QPushButton::clicked, this, &MainWindow::startAll);
        connect(m_pauseAllButton, &QPushButton::clicked, this, &MainWindow::pauseAll);

        QHBoxLayout* hControlLayout = new QHBoxLayout;
        hControlLayout->addWidget(m_startAllButton);
        hControlLayout->addWidget(m_pauseAllButton);

        QVBoxLayout* mainLayout = new QVBoxLayout;
        mainLayout->addLayout(m_layout);
        mainLayout->addLayout(hControlLayout);

        centralWidget->setLayout(mainLayout);
    }

    void MainWindow::openFile(int index) {
        QString filePath = QFileDialog::getOpenFileName(this, "Video Dosyasi Sec", "", "Video Files (*.mp4 *.avi)");
        if (!filePath.isEmpty()) {
            m_players[index]->stop(); // eger daha once calisiyorsa durdur
            m_players[index]->loadVideo(filePath);
            m_controls[index].fileNameLabel->setText("Dosya: " + QFileInfo(filePath).fileName());
        }
    }

    void MainWindow::updateFrame(int index, const QImage& frame) {
        m_controls[index].videoLabel->setPixmap(QPixmap::fromImage(frame).scaled(320, 240, Qt::KeepAspectRatio));
    }

    void MainWindow::markFinished(int index) {
        m_controls[index].fileNameLabel->setText("Bitti: " + m_controls[index].fileNameLabel->text());
    }

    void MainWindow::startAll() {
        for (int i = 0; i < 4; ++i) {
            if (!m_players[i]->isRunning())
                m_players[i]->start();
        }
    }

    void MainWindow::pauseAll() {
        for (int i = 0; i < 4; ++i) {
            if (m_players[i]->isRunning())
                m_players[i]->pause();
        }
    }

} // namespace MOOP
