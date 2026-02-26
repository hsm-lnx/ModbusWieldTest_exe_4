#ifndef TRANSMODULE_H
#define TRANSMODULE_H

#include <QObject>
#include <QMainWindow>
#include <QMessageBox>
#include <QFileDialog>

#define LOGDEBUG qDebug()<<__FILE__<<__LINE__


class TransModule : public QObject
{
    Q_OBJECT
public:
    explicit TransModule(QObject *parent = nullptr);

private:
    QVector<quint16> intToVector(QVector<int>);

signals:
    void signal_sendTrans(const QVector<quint16> &);
    void signal_sendExec(const QVector<quint16> &);

public slots:
    void slot_recvTrans(QVector<int>);

};

#endif // TRANSMODULE_H
