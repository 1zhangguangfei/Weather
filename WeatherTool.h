#ifndef WEATHERTOOL_H
#define WEATHERTOOL_H
#include <QJsonDocument>
#include <QJsonParseError>
#include <QJsonObject>
#include <QJsonValue>
#include <QJsonArray>
#include <map>
#include <QFile>
#include <QCoreApplication>

class WeatherTool
{
public:
    WeatherTool(){
        // 1. 替换为资源路径
        QString fileName = ":/data/citycode-2019-08-23.json";
        QJsonParseError err;
        QFile file(fileName);
        // 2. 增加文件打开失败的错误处理
        bool ret = file.open(QIODevice::ReadOnly|QIODevice::Text);
        if (!ret) {
            qDebug() << "JSON文件打开失败：" << file.errorString();
            return; // 打开失败直接退出构造函数
        }
        QByteArray json = file.readAll();
        file.close();
        // 3. 增加JSON解析失败的错误处理
        QJsonDocument jsonDoc = QJsonDocument::fromJson(json,&err);
        if (err.error != QJsonParseError::NoError) {
            qDebug() << "JSON解析失败：" << err.errorString();
            return;
        }
        QJsonArray citys = jsonDoc.array();
        for(int i=0;i<citys.size();i++){
            QJsonObject cityObj = citys.at(i).toObject();
            QString code = cityObj.value("city_code").toString();
            QString city = cityObj.value("city_name").toString();
            if(code.size()>0){
                m_mapCity2Code.insert(std::pair<QString,QString>(city,code));
            }
        }
        // 调试输出：验证是否成功加载城市数据
        qDebug() << "成功加载" << m_mapCity2Code.size() << "个城市数据";
    }
    QString operator[](const QString& city){
        std::map<QString,QString>::iterator it = m_mapCity2Code.find(city);
        if(it==m_mapCity2Code.end()){
            it = m_mapCity2Code.find(city+u8"市");
        }
        if(it!=m_mapCity2Code.end()){
            return it->second;
        }
        return "000000000";
    }
private:
    std::map<QString,QString> m_mapCity2Code;
};

#endif // WEATHERTOOL_H


