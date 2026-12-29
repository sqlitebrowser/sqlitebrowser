#ifndef TESTEDITTABLEDIALOG_H
#define TESTEDITTABLEDIALOG_H

#include <QObject>
#include <QScopedPointer>
#include <QTemporaryDir>
#include <QWidget>

class TestEditTableDialog : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void foreignKeyWhileTypingName_data();
    void foreignKeyWhileTypingName();
    void foreignKeyChangedWhileNameIsEmpty();
    void foreignKeyToItselfWhileNameIsEmpty_data();
    void foreignKeyToItselfWhileNameIsEmpty();

private:
    QTemporaryDir m_dir;
    QScopedPointer<QWidget> m_editor;
};

#endif
