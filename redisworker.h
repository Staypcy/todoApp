#ifndef REDISWORKER_H
#define REDISWORKER_H

#include <QObject>
#include<hiredis.h>
#include<QString>
#include<QVariantMap>

class redisWorker : public QObject
{
    Q_OBJECT
public:
    explicit redisWorker(QObject *parent = nullptr);
    ~redisWorker();

    bool connectToredis(const QString&host="127.0.0.1",const int& port=6379);

    QString execCommand(QString &cmd);
    void disconnect();
public:
    redisContext* c;
signals:
};

#endif // REDISWORKER_H
