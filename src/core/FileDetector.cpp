
#include "FileDetector.h"

#include <QFileInfo>
#include <QMimeDatabase>
#include <QMimeType>

QString FileDetector::detect(const QString& filePath)
{
    QFileInfo file(filePath);

    if (!file.exists() || !file.isFile()) {
        return "Invalid file";
    }

    QMimeDatabase database;

    QMimeType mime = database.mimeTypeForFile(
        filePath,
        QMimeDatabase::MatchContent
    );

    QString result;

    result += "File name: " + file.fileName() + "\n";
    result += "Extension: " + file.suffix() + "\n";
    result += "MIME type: " + mime.name() + "\n";
    result += "Description: " + mime.comment() + "\n";
    result += "File size: " +
              QString::number(file.size()) + " bytes\n";

    return result;
}
