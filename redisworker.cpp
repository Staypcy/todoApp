#include "redisworker.h"

redisWorker::redisWorker(QObject *parent)
    : QObject{parent},c(nullptr)
{}

redisWorker::~redisWorker()
{
    disconnect();
}

bool redisWorker::connectToredis(const QString &host, const int &port)
{
    //限制时间
    struct timeval timeout={2,0};
    c=redisConnectWithTimeout(host.toStdString().c_str(),port,timeout);

    if(c==nullptr||c->err){
        if(c){
            qDebug()<<"connection error:"<<c->errstr;
            redisFree(c);
            return false;
        }
        else{
            qDebug()<<"connection error:"<<"c->err"<<" "<<c->err;
            return c;
        }
    }
    qDebug()<<"connected redis sccessfully";
    return true;
}

//用于解析，redis返回的数据（由函数redisCommand传回）
QString redisWorker::execCommand(QString &cmd)
{
    if(!c)return "connect failed";

    redisReply* reply=(redisReply*)redisCommand(c,cmd.toStdString().c_str());
    if(reply==nullptr)return "command failed";

    QString result;

    switch (reply->type) {
    case REDIS_REPLY_STRING:
        result=QString::fromStdString(std::string(reply->str,reply->len));
        break;
    case REDIS_REPLY_INTEGER:
        result=QString::number(reply->integer);
        break;
    case REDIS_REPLY_STATUS:
        result=QString::fromStdString(std::string(reply->str,reply->len));
        break;
    case REDIS_REPLY_NIL:
        break;
    case REDIS_REPLY_ERROR:
        result=QString("Errot:")+QString::fromStdString(std::string(reply->str,reply->len));
        break;
    default:
        result ="Unknow reply type";
        break;
    }
    freeReplyObject(reply);
    return result;
}

void redisWorker::disconnect()
{
    if(c){
        redisFree(c);
        c=nullptr;
        qDebug()<<"Disconnected from redis";
    }
}
