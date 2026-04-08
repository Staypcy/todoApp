#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include<QMessageBox>
#include<QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->textEdit->setReadOnly(true);
    ui->loadLine->setReadOnly(true);
    ui->keyLine->setPlaceholderText("请输入事项名称");
    ui->valueLine->setPlaceholderText("请输入deadline");

    redisworker=new redisWorker (this);
    if(!redisworker->connectToredis()){
        QMessageBox::warning(this,"Waring","连接失败，请重试");
    }
    connect(ui->setBtn,&QPushButton::clicked,[=](){
        QString key=ui->keyLine->text();
        QString value=ui->valueLine->text();
        if(key==""||value==""){
            QMessageBox::warning(this,"Waring","请输入文本!");
            return ;
        }
        QString cmd=QString("SET %1 %2").arg(key,value);
        QString result=redisworker->execCommand(cmd);
        ui->loadLine->setText("SET命令:"+result);
    });
    connect(ui->getBtn,&QPushButton::clicked,[=](){
        QString key=ui->keyLine->text();
        if(key==""){
            ui->loadLine->setText("请输入");
            return;
        }

        QString cmd=QString("GET %1").arg(key);
        QString result=redisworker->execCommand(cmd);

        ui->textEdit->append(key+" deadline为 "+result);
        ui->loadLine->setText("GET命令:"+result);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}
