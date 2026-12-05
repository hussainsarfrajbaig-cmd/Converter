
#include "MainWindow.h"

#include "../core/FileDetector.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QFileDialog>
#include <QMimeData>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QUrl>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("QuickConvert");
    setMinimumSize(650, 450);

    setAcceptDrops(true);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *layout = new QVBoxLayout(central);

    titleLabel = new QLabel("QuickConvert", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
    );

    instructionLabel = new QLabel(
        "Drag and drop a file here\n"
        "or select a file manually.",
        this
    );

    instructionLabel->setAlignment(Qt::AlignCenter);
    instructionLabel->setStyleSheet(
        "font-size: 16px;"
        "color: gray;"
    );

    selectButton = new QPushButton("Choose File", this);
    selectButton->setMinimumHeight(45);

    fileInfoLabel = new QLabel(
        "No file selected.",
        this
    );

    fileInfoLabel->setAlignment(Qt::AlignLeft);
    fileInfoLabel->setWordWrap(true);
    fileInfoLabel->setStyleSheet(
        "padding: 15px;"
        "background-color: palette(alternate-base);"
        "border-radius: 10px;"
    );

    layout->addStretch();
    layout->addWidget(titleLabel);
    layout->addSpacing(20);
    layout->addWidget(instructionLabel);
    layout->addSpacing(20);
    layout->addWidget(selectButton);
    layout->addSpacing(20);
    layout->addWidget(fileInfoLabel);
    layout->addStretch();

    connect(
        selectButton,
        &QPushButton::clicked,
        this,
        &MainWindow::selectFile
    );
}

void MainWindow::selectFile()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select a file",
        QString(),
        "All Files (*)"
    );

    if (!filePath.isEmpty()) {
        processFile(filePath);
    }
}

void MainWindow::processFile(const QString& filePath)
{
    QString information = FileDetector::detect(filePath);

    fileInfoLabel->setText(information);
}

void MainWindow::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void MainWindow::dropEvent(QDropEvent *event)
{
    const QList<QUrl> urls = event->mimeData()->urls();

    for (const QUrl& url : urls) {
        if (url.isLocalFile()) {
            processFile(url.toLocalFile());
            break;
        }
    }

    event->acceptProposedAction();
}
