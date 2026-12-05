
#ifndef FILEDETECTOR_H
#define FILEDETECTOR_H

#include <QString>

class FileDetector
{
public:
    static QString detect(const QString& filePath);
};

#endif
