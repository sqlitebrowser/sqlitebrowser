#ifndef TESTPROJECTFILE_H
#define TESTPROJECTFILE_H

#include <QObject>

class TestProjectFile : public QObject
{
    Q_OBJECT

private slots:
    void browseDataTableSettingsXmlRoundTrip();
};

#endif // TESTPROJECTFILE_H
